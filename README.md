# M5StickCPlus2 MQTT Billboard

An IoT billboard display built with M5StickCPlus2 that receives and displays messages via MQTT. Perfect for displaying notifications, messages, or data in real-time on a small portable device.

## 🎯 What It Does

This project turns an M5StickCPlus2 into a wireless message display that:
- Connects to your WiFi network
- Subscribes to an MQTT topic
- Displays incoming messages on its screen
- Automatically handles long text with word wrapping

## 📦 Hardware Requirements

- **M5StickCPlus2** - ESP32-based development board with LCD display
- USB-C cable for power and programming

## 💻 Software Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) (version 2.x recommended)
- [Docker](https://www.docker.com/) (for running MQTT broker)
- Arduino libraries (install via Library Manager):
  - `M5StickCPlus2` by M5Stack
  - `PubSubClient` by Nick O'Leary

## 🚀 Quick Start

### Step 1: Set Up the MQTT Broker

The project includes a Docker Compose configuration for running a Mosquitto MQTT broker.

```bash
# Start the MQTT broker
docker-compose up -d

# Check if it's running
docker ps

# View logs (optional)
docker logs mosquitto
```

The MQTT broker will be available at:
- **Host**: `192.168.0.250` (or your machine's IP)
- **Port**: `1883` (standard MQTT)

### Step 2: Configure the Arduino Sketch

Open `billboard.ino` in Arduino IDE and update these settings:

```cpp
// WiFi credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// MQTT broker settings
const char* mqtt_server = "192.168.0.250";  // Your MQTT broker IP
const int mqtt_port = 1883;
const char* mqtt_topic = "IOT";  // Topic to subscribe to
```

**Important**: The MQTT server IP should match your machine's local network IP where Docker is running.

### Step 3: Upload to M5StickCPlus2

1. Connect M5StickCPlus2 to your computer via USB-C
2. In Arduino IDE, select the board: **Tools → Board → M5StickCPlus2**
3. Select the correct port: **Tools → Port** (e.g., /dev/cu.usbserial-xxx on macOS)
4. Click **Upload** button

### Step 4: Verify Connection

After uploading, the M5StickCPlus2 screen will show:
- "Connecting WiFi..." → "WiFi connected" + IP address
- "Connecting MQTT..." → "Connected!"
- "Subscribed: IOT"
- "Waiting for msgs..."

## 📨 Sending Messages to the Billboard

You can send messages to your billboard using several methods:

### Method 1: Using mosquitto_pub (Command Line)

First, install the Mosquitto clients:
- **macOS**: `brew install mosquitto`
- **Ubuntu/Debian**: `sudo apt-get install mosquitto-clients`
- **Windows**: Download from [mosquitto.org](https://mosquitto.org/download/)

Send a simple message:
```bash
mosquitto_pub -h 192.168.0.250 -p 1883 -t IOT -m "Hello World!"
```

Send a longer message with spaces:
```bash
mosquitto_pub -h 192.168.0.250 -p 1883 -t IOT -m "This is a longer message that will wrap on the display"
```

Send multi-line messages:
```bash
mosquitto_pub -h 192.168.0.250 -p 1883 -t IOT -m "Line 1
Line 2
Line 3"
```

### Method 2: Using MQTT Web Client

Use an online MQTT client like [MQTT Explorer](https://mqtt-explorer.com/) or web-based clients:

1. Visit [HiveMQ Web Client](https://www.hivemq.com/mqtt-websocket-client/)
2. Enter broker address: `192.168.0.250` (or your broker's IP)
3. Port: `1883`
4. Click "Connect"
5. In the "Publish" section:
   - Topic: `IOT`
   - Message: Your text
   - Click "Publish"

### Method 3: Using Python Script

Install paho-mqtt:
```bash
pip install paho-mqtt
```

Create a script `send_message.py`:
```python
import paho.mqtt.client as mqtt

client = mqtt.Client()
client.connect("192.168.0.250", 1883, 60)
client.publish("IOT", "Hello from Python!")
client.disconnect()
```

Run it:
```bash
python send_message.py
```

### Method 4: Using Node.js

Install mqtt package:
```bash
npm install mqtt
```

Create a script `send_message.js`:
```javascript
const mqtt = require('mqtt');

const client = mqtt.connect('mqtt://192.168.0.250:1883');

client.on('connect', () => {
  client.publish('IOT', 'Hello from Node.js!', () => {
    client.end();
  });
});
```

Run it:
```bash
node send_message.js
```

### Method 5: Using curl (HTTP API)

If you have an HTTP-to-MQTT gateway set up, you can use curl:
```bash
curl -X POST http://192.168.0.250:1883/api/IOT \
  -H "Content-Type: text/plain" \
  -d "Your message here"
```

## ⚙️ Configuration Options

### Changing the Topic

To use a different MQTT topic, modify in `billboard.ino`:
```cpp
const char* mqtt_topic = "your/custom/topic";
```

When sending messages, use the same topic:
```bash
mosquitto_pub -h 192.168.0.250 -p 1883 -t "your/custom/topic" -m "Your message"
```

### Adjusting Display Settings

You can customize the display appearance:

**Text size** (line ~60):
```cpp
M5.Lcd.setTextSize(2);  // 1-5 available
```

**Text color** (line ~60):
```cpp
M5.Lcd.setTextColor(GREEN);  // BLACK, NAVY, DARKGREEN, DARKCYAN, MAROON, PURPLE, OLIVE, LIGHTGREY, DARKGREY, BLUE, GREEN, CYAN, RED, MAGENTA, YELLOW, WHITE
```

**Screen rotation** (line ~52):
```cpp
M5.Lcd.setRotation(3);  // 0-3 available
```

## 🐛 Troubleshooting

### M5StickCPlus2 won't connect to WiFi
- Verify WiFi credentials are correct
- Check if the network is 2.4GHz (ESP32 doesn't support 5GHz)
- Ensure the M5StickCPlus2 is within range of the router

### MQTT connection fails
- Verify the MQTT broker is running: `docker ps`
- Check the broker IP address matches your configuration
- Ensure port 1883 is not blocked by firewall
- View broker logs: `docker logs mosquitto`

### Messages not appearing on display
- Verify you're publishing to the correct topic (`IOT` by default)
- Check the broker logs: `docker logs mosquitto -f`
- Monitor serial output from M5StickCPlus2 in Arduino IDE
- Ensure the M5StickCPlus2 is connected to the broker (check screen)

### Docker container won't start
- Check if port 1883 is already in use: `lsof -i :1883` (macOS/Linux)
- Verify Docker is running: `docker --version`
- Check logs for errors: `docker-compose logs`

### Text is cut off or not wrapping properly
- The code automatically wraps text based on screen width
- Very long messages may need to be sent in multiple parts
- Adjust `charsPerLine` calculation if needed

## 📂 Project Structure

```
billboard/
├── billboard.ino              # Arduino sketch for M5StickCPlus2
├── docker-compose.yml         # Docker configuration for MQTT broker
├── mosquitto/
│   ├── config/
│   │   └── mosquitto.conf    # MQTT broker configuration
│   ├── data/                   # Persistent data storage
│   └── log/                    # Broker logs
└── README.md                   # This file
```

## 🔧 MQTT Broker Details

The Mosquitto broker runs with these default settings:
- **Protocol**: MQTT 3.1/3.1.1/5.0
- **Port**: 1883 (unencrypted), 9001 (WebSocket)
- **Authentication**: None (for local development)
- **Persistence**: Enabled (messages retained after restart)

For production use, you should:
- Enable authentication in `mosquitto/config/mosquitto.conf`
- Use TLS/SSL for encrypted connections
- Restrict access to specific clients

## 📝 Example Use Cases

- **Home automation dashboard** - Display sensor readings, alerts, or status
- **Notification system** - Show messages from various services
- **Digital signage** - Display announcements or schedules
- **Build status monitor** - Show CI/CD pipeline results
- **Weather station** - Display current weather conditions
- **Reminder display** - Show important reminders or tasks

## 🤝 Contributing

Feel free to submit issues, fork the repository, and create pull requests for any improvements.

## 📄 License

This project is open source and available for personal and commercial use.

## 🔗 Resources

- [M5StickCPlus2 Documentation](https://docs.m5stack.com/en/core/stickc_plus2)
- [MQTT Protocol](https://mqtt.org/)
- [Mosquitto Documentation](https://mosquitto.org/documentation/)
- [Arduino IDE](https://www.arduino.cc/en/software)