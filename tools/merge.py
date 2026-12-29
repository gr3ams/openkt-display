"""Combine the standard ESP32 Arduino default 4 MB build produced by pio run."""
from pathlib import Path
import sys
import os
import subprocess
root=Path(__file__).resolve().parents[1]
pio=Path(os.environ.get("PLATFORMIO_CORE_DIR",Path.home()/'.platformio'))
build=root/'.pio/build/kt'
boot=pio/'packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin'
if not boot.exists():
    sys.exit('Set PLATFORMIO_CORE_DIR to your PlatformIO Core folder.')
subprocess.run([sys.executable,'-m','esptool','--chip','esp32','merge_bin','-o',str(root/'KT-Display-ESP32-v0.1.0.bin'),
 '0x1000',str(build/'bootloader.bin'),'0x8000',str(build/'partitions.bin'),
 '0xe000',str(boot),'0x10000',str(build/'firmware.bin')],check=True)
