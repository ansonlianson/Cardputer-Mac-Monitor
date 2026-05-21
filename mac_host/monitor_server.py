import asyncio
import psutil
import time
import json
import re
import os
from bleak import BleakClient, BleakScanner

SERVICE_UUID = "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
CHARACTERISTIC_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8"

last_net_io = None
last_net_time = 0

e_core = 0.0
p_core = 0.0
cpu_w = 0.0
gpu_u = -1.0
gpu_w = 0.0
ane_w = 0.0
soc_power_w = 0.0

def format_gb(bytes_val):
    return f"{bytes_val / (1024**3):.1f}G"

def format_kb(bytes_val):
    if bytes_val < 1024*1024:
        return f"{bytes_val / 1024:.0f}K"
    return f"{bytes_val / (1024**2):.1f}M"

async def poll_powermetrics():
    global e_core, p_core, cpu_w, gpu_u, gpu_w, ane_w, soc_power_w
    while True:
        try:
            proc = await asyncio.create_subprocess_exec(
                "sudo", "powermetrics", "--samplers", "cpu_power,gpu_power", "-n", "1", "-i", "1000",
                stdout=asyncio.subprocess.PIPE,
                stderr=asyncio.subprocess.DEVNULL
            )
            stdout, _ = await proc.communicate()
            text = stdout.decode('utf-8', errors='ignore')
            
            # For debugging just in case, write to file
            with open("powermetrics_dump.txt", "w") as f:
                f.write(text)
            
            # E-Cores
            e_matches = re.findall(r'E\d*-Cluster HW active residency:\s*([\d\.]+)%', text)
            if e_matches:
                e_core = sum(float(m) for m in e_matches) / len(e_matches)
            else:
                # fallback
                e_match2 = re.search(r'E-Cluster HW active residency:\s*([\d\.]+)%', text)
                if e_match2: e_core = float(e_match2.group(1))
            
            # P-Cores
            p_matches = re.findall(r'P\d*-Cluster HW active residency:\s*([\d\.]+)%', text)
            if p_matches:
                p_core = sum(float(m) for m in p_matches) / len(p_matches)
            else:
                p_match2 = re.search(r'P-Cluster HW active residency:\s*([\d\.]+)%', text)
                if p_match2: p_core = float(p_match2.group(1))
            
            # Power (mW to W)
            cw_match = re.search(r'CPU Power:\s*([\d]+)\s*mW', text)
            if cw_match: cpu_w = float(cw_match.group(1)) / 1000.0
            
            gw_match = re.search(r'GPU Power:\s*([\d]+)\s*mW', text)
            if gw_match: gpu_w = float(gw_match.group(1)) / 1000.0
                
            aw_match = re.search(r'ANE Power:\s*([\d]+)\s*mW', text)
            if aw_match: ane_w = float(aw_match.group(1)) / 1000.0
            
            pwr_match = re.search(r'Combined Power.*?:\s*([\d]+)\s*mW', text)
            if pwr_match: soc_power_w = float(pwr_match.group(1)) / 1000.0
            
            # GPU Residency
            g_match = re.search(r'GPU HW active residency:\s*([\d\.]+)%', text)
            if g_match: 
                gpu_u = float(g_match.group(1))
            else:
                # If residency is missing but power is there, we at least have power
                pass

        except Exception as e:
            print("Powermetrics error:", e)
            await asyncio.sleep(2)

def get_stats():
    global last_net_io, last_net_time
    
    cpu = psutil.cpu_percent(interval=None)
    
    mem = psutil.virtual_memory()
    ram_p = mem.percent
    ram_app = mem.active / (1024**3)
    ram_wire = getattr(mem, 'wired', 0) / (1024**3)
    ram_free = mem.available / (1024**3)
    
    net_io = psutil.net_io_counters()
    now = time.time()
    net_up = 0
    net_dn = 0
    if last_net_io is not None:
        dt = now - last_net_time
        net_up = (net_io.bytes_sent - last_net_io.bytes_sent) / dt
        net_dn = (net_io.bytes_recv - last_net_io.bytes_recv) / dt
    last_net_io = net_io
    last_net_time = now

    try:
        disk = psutil.disk_usage('/System/Volumes/Data')
    except:
        disk = psutil.disk_usage('/')
    dp = disk.percent
    du = format_gb(disk.used)
    df = format_gb(disk.free)

    batt = psutil.sensors_battery()
    bp = 0
    bc = 0
    if batt:
        bp = int(batt.percent)
        bc = 1 if batt.power_plugged else 0

    uptime_seconds = now - psutil.boot_time()
    days = int(uptime_seconds // 86400)
    hours = int((uptime_seconds % 86400) // 3600)
    uptime_str = f"{days}d {hours}h"

    processes = []
    for proc in psutil.process_iter(['name', 'cpu_percent', 'memory_info']):
        try:
            info = proc.info
            if info['cpu_percent'] is None:
                info['cpu_percent'] = 0.0
            if info['memory_info'] is None:
                info['memory_info'] = 0
            else:
                info['memory_info'] = info['memory_info'].rss
                
            if info['name'] and info['name'] not in ['kernel_task', 'WindowServer', 'Idle']:
                processes.append(info)
        except (psutil.NoSuchProcess, psutil.AccessDenied, psutil.ZombieProcess):
            pass
            
    top_cpu = sorted(processes, key=lambda p: p['cpu_percent'], reverse=True)[:3]
    top_c = [f"{p['name'][:10]}: {p['cpu_percent']:.1f}%" for p in top_cpu]
    
    top_ram = sorted(processes, key=lambda p: p['memory_info'], reverse=True)[:3]
    top_r = [f"{p['name'][:10]}: {format_gb(p['memory_info'])}" for p in top_ram]

    data = {
        "c": round(cpu, 1),
        "ce": round(e_core, 1),
        "cp": round(p_core, 1),
        "cw": round(cpu_w, 2),
        "r": round(ram_p, 1),
        "ra": round(ram_app, 1),
        "rw": round(ram_wire, 1),
        "rf": round(ram_free, 1),
        "nu": format_kb(net_up),
        "nd": format_kb(net_dn),
        "gu": round(gpu_u, 1),
        "gw": round(gpu_w, 2),
        "aw": round(ane_w, 2),
        "tp": round(soc_power_w, 2),
        "dp": dp,
        "du": du,
        "df": df,
        "bp": bp,
        "bc": bc,
        "up": uptime_str,
        "tc": top_c,
        "tr": top_r
    }
    return json.dumps(data, separators=(',', ':'))

async def run():
    print("Scanning for Cardputer-Mac BLE device...")
    devices_dict = await BleakScanner.discover(timeout=10.0, return_adv=True)
    cardputer_device = None
    for addr, (d, adv) in devices_dict.items():
        uuids = [u.lower() for u in adv.service_uuids]
        if (d.name and "Cardputer-Mac" in d.name) or (SERVICE_UUID.lower() in uuids):
            cardputer_device = d
            break
            
    if not cardputer_device:
        print("Cardputer-Mac not found!")
        return

    print(f"Found Cardputer-Mac: {cardputer_device.address}")
    
    async with BleakClient(cardputer_device) as client:
        print(f"Connected: {client.is_connected}")
        while True:
            payload = get_stats()
            print(f"Sending JSON ({len(payload)}B): {payload}")
            try:
                await client.write_gatt_char(CHARACTERISTIC_UUID, payload.encode('utf-8'))
            except Exception as e:
                print(f"Write failed, disconnected? {e}")
                break
            await asyncio.sleep(1)

if __name__ == "__main__":
    print("Starting Mac Performance Monitor Advanced BLE Host")
    psutil.cpu_percent(interval=0.1)
    last_net_io = psutil.net_io_counters()
    last_net_time = time.time()
    
    loop = asyncio.get_event_loop()
    loop.create_task(poll_powermetrics())
    loop.run_until_complete(run())
