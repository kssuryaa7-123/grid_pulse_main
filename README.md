# ⚡ GridPulse: Edge-AI Transformer Health Monitoring & Protection System

GridPulse is a comprehensive, hybrid edge/cloud system designed to monitor, analyze, and protect electrical distribution transformers in real-time. By leveraging AC-coupled sensor arrays on an **Arduino UNO Q (STM32U5 + Qualcomm QRB2210)**, running local machine learning inference (LSTM & Random Forest) on an **AI PC**, and serving a responsive **high-tech touchscreen dashboard**, GridPulse provides an all-in-one protection relay and condition-monitoring solution.

---

## 👥 Developers & Contact Info
* **Yuvan Balaji B** - `yuvanbalajib.ec24@bitsathy.ac.in`
* **Jeya suryaa ks** - `jeyasuryaaks.ec24@bitsathy.ac.in`
* **Rishikesh.S** - `rishikeshs.ec24@bitsathy.ac.in`
* **SARWINA M** - `sarwinam.ec25@bitsathy.ac.in`
* **DANSIKHA SREE B K** - `dansikhasreebk.ec25@bitsathy.ac.in`

---

## 📐 System Architecture Diagram

GridPulse utilizes a hybrid edge-compute model to minimize latency, protect safety critical features, and execute deep learning models:

```
+-----------------------------------------------------------------+
|                   Device 1: Arduino UNO Q                       |
|                                                                 |
|  +-----------------------+              +--------------------+  |
|  |  STM32U5 MCU Firmware |              | QRB2210 Linux Host |  |
|  |  - DS18B20 (Oil Temp) |  UART / RPC  | - C++ Daemon       |  |
|  |  - DHT11 (Ambient)    | <----------> | - JSON Enc/Dec     |  |
|  |  - ACS712 (AC-Current)|              | - Wi-Fi Manager    |  |
|  |  - MPU6050 (Vibration)|              | - TLS MQTT Client  |  |
|  +-----------+-----------+              +---------+----------+  |
+--------------|------------------------------------|-------------+
               | USB Serial / UART                  | TLS (MQTTS)
               v (JSON/CSV Telemetry)               v
+--------------+------------------------------------+------------+
|                        AI PC Host                               |
|                                                                 |
|  +-----------------------+              +--------------------+  |
|  |  Local Python Bridge  |  WebSockets  |   Local MQTT Broker|  |
|  |  - Runs ML Inference  | <----------> |   (e.g., HiveMQ /  |  |
|  |  - RF / LSTM Models   |              |    Mosquitto)      |  |
|  +-----------+-----------+              +---------+----------+  |
|              |                                    |             |
|              v Local WebSocket Hub (Port 8765)    |             |
|  +-----------+-----------+                        |             |
|  |   HTML5 Web Dashboard | <----------------------+             |
|  |   (Port 8000 Kiosk UI)|         MQTT WebSockets              |
|  +-----------+-----------+                                      |
+--------------|--------------------------------------------------+
               v HDMI Video + USB Touch
+--------------+--------------------------------------------------+
|            7-Inch HDMI Touch Screen (800x480)                   |
+-----------------------------------------------------------------+
```

---

## 📂 Repository Structure & Navigation

The codebase is organized into modular components representing the physical boundaries of the edge hardware and host PC:

```text
hackathon1/
├── Arduino_Uno_Q_Project/         # Core Microcontroller & Linux Board code
│   ├── STM32U5/                  # MCU firmware source (drivers for current, temp, vibration, relay actuators)
│   ├── QRB2210/                  # C++ Linux daemon source running on Qualcomm MPU host (handles MQTTS + RPC bridge)
│   └── GridPulse_TemporalAI/     # Python-based LSTM AI Training & ONNX Inference pipeline
│       ├── requirements.txt      # Core dependencies for the advanced LSTM model
│       └── 09_inference_service.py # AI microservice (runs LSTM ONNX + Bayesian fusion on port 50005)
│
├── grid_pulse-edgeai/            # Sandbox for Random Forest classifier prototype
│   ├── train_model.py            # Generates a synthetic dataset and trains a Random Forest model
│   ├── predict.py                # Command-line tool to verify ML predictions
│   ├── transformer_dataset.csv   # Training dataset containing simulated fault classes
│   └── transformer_model.pkl     # Exported Random Forest model binary
│
├── mobile-phone ui/              # Static HTML5/JavaScript dashboard & WebSocket gateway
│   ├── index.html / style.css    # Responsive dashboard UI optimized for 800x480 touch display
│   ├── app.js                    # WebSockets handler, interactive gauges, and charts logic
│   ├── server.py                 # Combined HTTP Web Server (port 8000) and WebSocket broadcast hub (port 8765)
│   └── bridge.py                 # Serial-to-WebSocket bridge that runs local Random Forest predictions
│
├── LICENSE                       # MIT Open-Source License
├── .gitignore                    # Git exclusions file
└── README.md                     # This file
```

---

## 🛠️ Setup Instructions (From Scratch)

### 1. Prerequisites
Ensure you have the following installed on your AI PC:
* **Python 3.10+**
* **Node.js** (Optional, only if running advanced node tooling; Python handles server hosting out-of-the-box)
* **Arduino IDE or CLI** (with STM32 and Arduino UNO Q board supports setup)
* **An MQTT Broker** (like Mosquitto or HiveMQ Local Instance) running on the AI PC.

### 2. Dependency Installation
Open your terminal and install Python packages for both the AI PC bridge/inference engine and training pipelines:

```bash
# Clone the repository
git clone <your-repo-url>
cd hackathon1

# Install dependencies for the dashboard and Random Forest pipeline
pip install pyserial joblib pandas websockets scikit-learn

# Install dependencies for the advanced LSTM pipeline
cd Arduino_Uno_Q_Project/GridPulse_TemporalAI
pip install -r requirements.txt
cd ../..
```

---

## 🚀 Run & Usage Instructions

### Step 1: Microcontroller Setup & Deployment
If you are integrating physical hardware:
1. Connect the **STM32U5** board and the **QRB2210** MPU via UART.
2. Upload the MCU firmware in [Arduino_Uno_Q_Project/STM32U5](file:///d:/Hackaton1/Arduino_Uno_Q_Project/STM32U5).
3. Compile and deploy the C++ Linux daemon in [Arduino_Uno_Q_Project/QRB2210](file:///d:/Hackaton1/Arduino_Uno_Q_Project/QRB2210).

*(If running without hardware, the system falls back to synthetic telemetry loops).*

### Step 2: Start the Web & WebSocket Server
Start the local server on your AI PC to host the dashboard interface and receive WebSocket broadcasts:
```bash
cd "mobile-phone ui"
python server.py
```
* **Dashboard URL**: `http://localhost:8000`
* **WebSocket Port**: `ws://localhost:8765`

### Step 3: Run the AI Model & Serial Bridge
With the server running, launch the bridge script. It reads the incoming microcontroller serial stream, runs the machine learning model (`transformer_model.pkl`) to classify the transformer health state, feeds the dashboard UI, and writes commands back to the STM32:
```bash
# Run on Windows
python bridge.py --port COM3

# Run on Linux / macOS / Raspberry Pi
python bridge.py --port /dev/ttyUSB0
```

### Step 4: Kiosk Touchscreen Configuration (Optional)
To display the UI on a 7-inch HDMI Touchscreen:
1. Right-click your desktop -> **Display settings** -> set resolution to **800x480** (Landscape).
2. Open Chrome or Edge, navigate to `http://localhost:8000`.
3. Drag the browser window to the 7-inch screen and press **F11** to toggle Fullscreen/Kiosk Mode.

---

## 🧪 Testing Instructions

To verify the installation and test the ML classifiers:

1. **Verify Random Forest AI Classifier (Sandbox)**:
   ```bash
   cd grid_pulse-edgeai
   # Run prediction test with custom features
   python predict.py
   ```
2. **Train Model on Custom Scenarios**:
   You can regenerate datasets and retrain the Random Forest model:
   ```bash
   cd grid_pulse-edgeai
   python train_model.py
   ```
3. **Verify LSTM Temporal AI Pipeline**:
   ```bash
   cd Arduino_Uno_Q_Project/GridPulse_TemporalAI
   python run_pipeline.py
   ```

---

## 📝 Engineering Notes

* **AC-Coupled Current Sensing**: ACS712 current sensor data experiences severe DC baseline drift. GridPulse solves this at the hardware-firmware layer using variance calculations over 20ms AC cycles ($Var = E[X^2] - (E[X])^2$) to dynamically offset drift.
* **RPC Interface Safety**: The Go-based bridge router marshals data types strictly. Changing the return values of `rpc_get_health_state` to integer types will crash the Go bridge with `panic: unsupported type: int8`. They must remain serialized as `String` objects.
* **Deterministic Fallback**: In case of AI service latency or failure, the STM32 has hardcoded hardware overrides (`protection.cpp`) that automatically trigger relays if current exceeds 20A or oil temp exceeds 75°C.

---

## 📜 References
* ACS712 Current Sensor Interfacing & Calibration Guides.
* scikit-learn Random Forest Classifier Documentation.
* PyTorch LSTM ONNX Export Guidelines.
* HiveMQ MQTTS Client Integration Manual.

---

## 📄 License
This project is licensed under the **MIT License**. See the [LICENSE](file:///d:/Hackaton1/LICENSE) file in the root folder for full details.
