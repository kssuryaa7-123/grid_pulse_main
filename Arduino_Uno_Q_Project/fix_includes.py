import os
import re

SKETCH_DIR = "/home/arduino/ArduinoApps/blinky/sketch"
headers = ["OneWire.h", "DallasTemperature.h", "DHT.h", "Adafruit_Sensor.h"]

for filename in os.listdir(SKETCH_DIR):
    filepath = os.path.join(SKETCH_DIR, filename)
    if os.path.isfile(filepath) and (filename.endswith(".ino") or filename.endswith(".cpp") or filename.endswith(".h")):
        with open(filepath, "r", encoding="utf-8", errors="ignore") as f:
            content = f.read()
        
        modified = content
        for h in headers:
            # Replace #include <header.h> with #include "header.h"
            pattern = r'#include\s+<' + re.escape(h) + r'>'
            replacement = f'#include "{h}"'
            modified = re.sub(pattern, replacement, modified)
        
        if modified != content:
            print(f"Fixing includes in: {filepath}")
            with open(filepath, "w", encoding="utf-8") as f:
                f.write(modified)
print("Done fixing includes.")
