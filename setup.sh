#!/bin/bash
set -e

echo "Starting automated setup..."

# 1. Install Dependencies
echo "Installing dependencies..."
sudo apt update
sudo apt install -y build-essential libcurl4-openssl-dev

# 2. Compile
echo "Compiling monitor..."
g++ -O3 monitor.cpp -o temp_monitor -lcurl

# 3. Create Service
echo "Creating systemd service..."
USER=$(whoami)
DIR=$(pwd)
SERVICE_FILE="/etc/systemd/system/temp_monitor.service"

# Use tee to write to the service file with sudo
echo "[Unit]
Description=Pi Temp Monitor C++
After=network.target

[Service]
ExecStart=$DIR/temp_monitor
WorkingDirectory=$DIR
Restart=always
RestartSec=5
User=$USER

[Install]
WantedBy=multi-user.target" | sudo tee $SERVICE_FILE > /dev/null

# 4. Enable & Start
echo "Enabling and starting service..."
sudo systemctl daemon-reload
sudo systemctl enable temp_monitor.service
sudo systemctl restart temp_monitor.service

echo "Setup complete! Monitor is running."
echo "Check status with: sudo systemctl status temp_monitor.service"
