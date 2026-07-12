# 🤖 GridPulse Edge AI Handoff & Prompt Guide
**Context:** Device 1 of an AI-based Transformer Monitoring and Protection System on the Arduino UNO Q.

This document serves as a handoff guide for hardware debugging and system testing. It is designed to bootstrap a new Antigravity coding assistant instance to understand the exact state of the project, including file paths, hardware calibrations, and working features that must not be modified.

---

## 📋 Copy-Paste Agent Bootstrap Prompt
Copy and paste the text block below into a new Antigravity chat window to align the AI instantly:

```text
Initialize context for the Arduino UNO Q Transformer Monitoring and Protection System project.

### ACTIVE FILE PATHS (PC)
* STM32U5 MCU Source Folder: C:/Arduino_Uno_Q_Project/STM32U5/
* QRB2210 MPU Daemon Folder: C:/Arduino_Uno_Q_Project/QRB2210/
* Temporal AI Pipeline Folder: C:/Arduino_Uno_Q_Project/GridPulse_TemporalAI/

### DEPLOYMENT DIRECTORIES (BOARD)
* STM32 Zephyr App Sketch: /home/arduino/ArduinoApps/blinky/sketch/
* MPU Linux Daemon: /home/arduino/UNO_Q_Linux/
* Python AI Socket Service: Running on Laptop/AI PC (forwarded via ADB reverse tcp:50005 tcp:50005)

### STABLE FUNCTIONAL COMPONENTS (DO NOT TOUCH OR MODIFY)
1. **AC-Coupled RMS Current Logic:** ACS712 readings are calculated in `SensorManager.cpp` using variance over a 20ms cycle (statistical variance = mean of squares - square of mean). This dynamically cancels out DC baseline offset drifts. Do not revert to raw analog reads.
2. **ACS712 Calibration Factors:** Phase R and Phase Y use a 30A sensor model (sensitivity = `0.066f`). Phase B (Blue) uses a 20A sensor model (sensitivity = `0.100f`). 
3. **MQTT TLS Client ID:** Client ID is configured as `transformer_device_001_board`. Do not change this to avoid session collisions on the HiveMQ broker.
4. **RPC String Cast Fix:** `rpc_get_health_state` and `rpc_get_system_health` return String objects (not integers) to prevent Go-based bridge router marshalling panics (unsupported type: int8).
5. **AI Microservice:** `09_inference_service.py` is running on port 50005 on the laptop. It manages a 60s sliding window and performs LSTM ONNX inferences combined with Bayesian Sensor Fusion.
6. **Thread-Safe PTY Process Spawning:** The daemon's `exec_cli` executes `arduino-router-cli` inside `/usr/bin/script` to prevent futex deadlocks caused by terminal checks in the statically linked CLI.

We are now in the hardware testing phase. Read the local `handoff_guide.md` file for exact build, compile, and run commands.
```

---

## 🛠️ Complete Local & Remote File Map

### PC File Structure (`C:\Arduino_Uno_Q_Project\`)
```text
C:\Arduino_Uno_Q_Project\
├── STM32U5/                    <-- Microcontroller Firmware Source Files
│   ├── sketch.ino              <-- Thin Arduino entry point scheduler
│   ├── sensor_manager.cpp / .h <-- Sensor aggregation & filtering
│   ├── ds18b20.cpp / .h        <-- Oil temp driver
│   ├── dht11.cpp / .h          <-- Ambient temp & humidity driver
│   ├── acs712.cpp / .h         <-- RMS AC current calculation
│   ├── mpu6050.cpp / .h        <-- Acceleration & Gyro registers
│   ├── relay.cpp / .h          <-- GPIO Relay actuators
│   ├── protection.cpp / .h     <-- Deterministic safety thresholds
│   ├── rpc_server.cpp / .h     <-- Bridge RPC server endpoints
│   ├── configuration.h         <-- Pin mapping and threshold definitions
│   └── logger.cpp / .h         <-- Serial debugger log prints
│
├── QRB2210/                    <-- MPU Linux Daemon Source Files
│   ├── Makefile                <-- Compilation settings
│   ├── main.cpp                <-- Main loop, TCP client, scheduling
│   ├── rpc_client.cpp / .h     <-- RPC client commands wrapper (with PTY spawning)
│   ├── mqtt_client.cpp / .h    <-- TLS HiveMQ broker communication
│   ├── json_serializer.cpp / .h<-- cJSON encoder
│   ├── network_manager.cpp / .h<-- Wi-Fi reconnection checker
│   ├── command_handler.cpp / .h<-- Inbound cloud command router
│   └── logger.cpp / .h         <-- Diagnostic MPU reporter
│
└── GridPulse_TemporalAI/       <-- Python AI files
    ├── 09_inference_service.py <-- Local TCP service on port 50005
    ├── config.py               <-- Central hyperparameters config
    └── export/
        └── transformer_lstm.onnx <-- Trained LSTM ONNX model file
```

---

## 💻 Essential Build & Run Commands

### 1. Flash & Restart Microcontroller (STM32U5)
Run these commands from your PC terminal to deploy firmware changes to the board:
```powershell
# 1. Push source files
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" push "C:\Arduino_Uno_Q_Project\STM32U5\." "/home/arduino/ArduinoApps/blinky/sketch/"

# 2. Fix header includes inside container
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" shell "python3 /home/arduino/fix_includes.py"

# 3. Compile and flash the MCU
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" shell "arduino-app-cli app restart user:blinky"
```

### 2. Run Python AI Microservice (On Laptop with ADB Reverse Tunnel)
Ensure the AI prediction service is running on the laptop, and the tunnel keepalive is active:
```powershell
# 1. Start the ADB reverse tunnel keepalive in a dedicated terminal
powershell -ExecutionPolicy Bypass -File "C:\Arduino_Uno_Q_Project\keep_tunnel.ps1"

# 2. Start the Python AI service
cd C:\Arduino_Uno_Q_Project\GridPulse_TemporalAI
python -X utf8 -u 09_inference_service.py --model lstm --port 50005
```

### 3. Compile & Run MPU Daemon (QRB2210)
Run these commands to compile inside the container and deploy to the host:
```powershell
# 1. Push source files to board
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" push "C:\Arduino_Uno_Q_Project\QRB2210\rpc_client.cpp" "/tmp/rpc_client.cpp"
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" push "C:\Arduino_Uno_Q_Project\QRB2210\main.cpp" "/tmp/main.cpp"

# 2. Copy to container and compile inside the Docker container
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" shell "docker cp /tmp/rpc_client.cpp blinky-main-1:/app/telemetry/rpc_client.cpp && docker cp /tmp/main.cpp blinky-main-1:/app/telemetry/main.cpp"
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" shell "docker exec blinky-main-1 sh -c 'cd /app/telemetry && g++ -Wall -O2 -std=c++17 -I. -c rpc_client.cpp -o rpc_client.o && g++ -Wall -O2 -std=c++17 -I. -c main.cpp -o main.o && g++ -Wall -O2 -std=c++17 -I. -o uno_q_telemetry main.o rpc_client.o mqtt_client.o json_serializer.o network_manager.o command_handler.o logger.o -lpaho-mqtt3cs -lcjson -lssl -lcrypto -lpthread'"

# 3. Deploy the compiled binary to the board host and launch it
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" shell "docker cp blinky-main-1:/app/telemetry/uno_q_telemetry /home/arduino/UNO_Q_Linux/uno_q_telemetry && chmod +x /home/arduino/UNO_Q_Linux/uno_q_telemetry"
& "C:\Users\yuvan\AppData\Local\Arduino15\packages\arduino\tools\adb\32.0.0\adb.exe" shell "pkill -9 -f uno_q_telemetry ; LD_LIBRARY_PATH=/home/arduino/lib /home/arduino/UNO_Q_Linux/uno_q_telemetry"
```

---

## 🔒 Components That Must NOT Be Modified

> [!WARNING]
> Do not make modifications to the following working blocks:
> * **AC-Coupled Current Calculations:** In `acs712.cpp`, do not change the statistical variance computation. Doing so will reintroduce DC drift noise, showing false current draws of $1.5\text{ A}$ to $2.2\text{ A}$ when no load is connected.
> * **ACS712 Sensor Calibration Factors:** Phase B has a 20A ACS712 sensor (`ACS712_SENS_20A = 0.100f`), while Phase R and Phase Y have 30A sensors (`ACS712_SENS_30A = 0.066f`). Keep them separate.
> * **MQTT Client ID:** Must remain `transformer_device_001_board`. Changing this to the generic ID causes instant connection drops (error code -1) on HiveMQ due to session collisions.
> * **RPC String Casts:** The return values of `rpc_get_health_state` and `rpc_get_system_health` in `rpc_server.cpp` must remain serialized as `String` objects. Changing them to `int` causes Go's MessagePack deserializer inside `arduino-router-cli` to throw an unhandled `panic: unsupported type: int8` when handling small numbers.
> * **PTY Script Wrapping:** The `/usr/bin/script -q -c` wrapping around `arduino-router-cli` must not be removed. Without this, the static binary halts on a deadlock wait if run from a pipe-directed daemon.
