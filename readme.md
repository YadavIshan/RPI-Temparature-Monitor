# RPi Temp Monitor (C++)

A high-performance, lightweight C++ service for Raspberry Pi that monitors CPU temperature. It sends an iOS push notification via **ntfy.sh** if the temperature exceeds a threshold for 5 consecutive checks.

I built this to be as "lean" as possible, using direct kernel reads and C++ to keep memory usage under 1MB.

---

## How it Works
- **Interval**: Checks every 3 minutes.
- **Trigger**: Requires 5 consecutive breaches (15 mins total) to avoid alerts on temporary spikes.
- **Cooldown**: Once an alert is sent, it silences itself for 1 hour to prevent notification fatigue.
- **iOS Integration**: Uses `libcurl` to talk to the ntfy.sh API.

---

## Prerequisites
You need the `curl` development library to compile the code:

```bash
sudo apt update
sudo apt install build-essential libcurl4-openssl-dev
```

## Setup Instructions

### Automated Setup (Recommended)
Run the included setup script to install dependencies, compile, and install the service automatically:

```bash
chmod +x setup.sh
./setup.sh
```

### Manual Setup

### 1. iPhone Setup
Download the ntfy app from the App Store.

Subscribe to a unique topic name (e.g., `my_private_pi_alert_99`).

Update the `TOPIC_URL` in `monitor.cpp` with your unique topic.

### 2. Build the Project
Compile the source code into a binary:

```bash
g++ -O3 monitor.cpp -o temp_monitor -lcurl
```

### 3. Install as a Background Service
To ensure the monitor starts automatically on boot and stays running:

Create the service file:

```bash
sudo nano /etc/systemd/system/temp_monitor.service
```

Paste the following configuration (adjust the path/user if your username isn't `pi`):

```ini
[Unit]
Description=Pi Temp Monitor C++
After=network.target

[Service]
ExecStart=/home/pi/temp_monitor
WorkingDirectory=/home/pi
Restart=always
RestartSec=5
User=pi

[Install]
WantedBy=multi-user.target
```

Enable and start the service:

```bash
sudo systemctl daemon-reload
sudo systemctl enable temp_monitor.service
sudo systemctl start temp_monitor.service
```

## Development Workflow
If you modify `monitor.cpp` (e.g., changing the temperature threshold or interval):

1. Re-compile:
   ```bash
   g++ -O3 monitor.cpp -o temp_monitor -lcurl
   ```

2. Restart:
   ```bash
   sudo systemctl restart temp_monitor.service
   ```

## Debugging
Check if the service is alive:

```bash
sudo systemctl status temp_monitor.service
```

See real-time logs:

```bash
journalctl -u temp_monitor.service -f
```