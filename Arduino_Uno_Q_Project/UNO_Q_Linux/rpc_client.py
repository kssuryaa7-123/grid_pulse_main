import time
import sys
from arduino.app_utils import *

def main():
    print("=========================================")
    print("Arduino UNO Q - RPC Client Verification")
    print("=========================================")
    
    # 1. Call GetSensorData
    try:
        print("\n[RPC] Calling GetSensorData()...")
        sensor_data_str = Bridge.call("GetSensorData")
        print(f"[RPC] Result: {sensor_data_str}")
        
        # Parse comma-separated string
        parts = sensor_data_str.split(",")
        if len(parts) >= 16:
            print("Parsed Sensor Data:")
            print(f"  Transformer Temp : {parts[0]} C")
            print(f"  Ambient Temp     : {parts[1]} C")
            print(f"  Humidity         : {parts[2]} %")
            print(f"  Current R        : {parts[3]} A")
            print(f"  Current Y        : {parts[4]} A")
            print(f"  Current B        : {parts[5]} A")
            print(f"  Accel X/Y/Z      : {parts[6]}, {parts[7]}, {parts[8]} g")
            print(f"  Gyro X/Y/Z       : {parts[9]}, {parts[10]}, {parts[11]} deg/s")
            print(f"  Relay R/Y/B State: {parts[12]}, {parts[13]}, {parts[14]}")
            print(f"  Timestamp        : {parts[15]}")
        else:
            print("[WARN] Received data has fewer fields than expected.")
    except Exception as e:
        print(f"[ERROR] GetSensorData failed: {e}")
        
    # 2. Check current protection status
    try:
        print("\n[RPC] Calling IsProtectionEnabled()...")
        enabled = Bridge.call("IsProtectionEnabled")
        print(f"[RPC] Result: {enabled}")
    except Exception as e:
        print(f"[ERROR] IsProtectionEnabled failed: {e}")

    # 3. Disable protection to test manual relay control
    try:
        print("\n[RPC] Calling EnableProtection(False)...")
        res = Bridge.call("EnableProtection", False)
        print(f"[RPC] Result: {res}")
        
        print("\n[RPC] Calling ResetTrip(-1) to engage all relays...")
        res = Bridge.call("ResetTrip", -1)
        print(f"[RPC] Result: {res}")
        
        # Wait 500ms and check status to ensure they stay ON
        time.sleep(0.5)
        relay_status_str = Bridge.call("GetRelayStatus")
        print(f"[RPC] Relay Status (After 500ms delay, bypass active): {relay_status_str}")
        
        # Check health
        health = Bridge.call("GetSystemHealth")
        print(f"[RPC] System Health (bypass active): {health} ({'HEALTHY' if health == 0 else 'FAULT/TRIPPED'})")
    except Exception as e:
        print(f"[ERROR] Bypass testing failed: {e}")

    # 4. Re-enable protection to test safety shutdown trigger
    try:
        print("\n[RPC] Calling EnableProtection(True)...")
        res = Bridge.call("EnableProtection", True)
        print(f"[RPC] Result: {res}")
        
        # Wait 200ms for safety loop to run (runs every 50ms)
        time.sleep(0.2)
        relay_status_str = Bridge.call("GetRelayStatus")
        print(f"[RPC] Relay Status (After 200ms safety evaluation): {relay_status_str}")
        
        # Check health
        health = Bridge.call("GetSystemHealth")
        print(f"[RPC] System Health (safety active): {health} ({'HEALTHY' if health == 0 else 'FAULT/TRIPPED'})")
    except Exception as e:
        print(f"[ERROR] Safety re-enable testing failed: {e}")

if __name__ == "__main__":
    main()
