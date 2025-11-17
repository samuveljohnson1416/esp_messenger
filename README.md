# ESP32 WebSocket Servo Controller

A minimal ESP32 project that exposes a WebSocket server (port 81) to receive servo control commands and an accompanying standalone HTML client page (`esp32_controller.html`) you can open on your phone or desktop to control the servo angle in real time.

## Features
- WebSocket control of a servo on pin 18 (ESP32).
- Simple textual commands (e.g. `open`, `close`, `middle`, `servo 135`).
- Automatic WiFi reconnection & periodic status/IP display on serial.
- Polished responsive HTML controller UI with quick action buttons and angle slider.

## Hardware Requirements
- ESP32 development board.
- Servo motor (tested with typical 0–180° hobby servo).
- External 5V supply for servo if current draw exceeds board capability (recommended).
- Common ground between ESP32 and servo power supply.

## Wiring
| Component | ESP32 Pin |
|-----------|-----------|
| Servo signal | 18 |
| Servo VCC | 5V (or external) |
| Servo GND | GND |

Update `SERVO_PIN` in code if you change the pin.

## WiFi Configuration
Edit `wifitest.ino`:
```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
```
Avoid committing real credentials to a public repository. Options:
1. Replace with placeholders before pushing.
2. Use a separate header file (e.g. `secrets.h`, add it to `.gitignore`).
3. Use environment-based provisioning if expanding the project.

## Build & Upload
### Arduino IDE
1. Install ESP32 boards (Boards Manager > ESP32).
2. Open `wifitest.ino`.
3. Set your board & port (Tools menu).
4. Replace WiFi credentials (or include `secrets.h`).
5. Click Upload.

### PlatformIO (Optional)
You can later add a `platformio.ini` for more reproducible builds. Not required now.

## Runtime & Usage
1. After upload, open Serial Monitor at 115200 baud.
2. Wait for the WiFi connection success message. Copy the printed IP address.
3. Open `esp32_controller.html` locally in any modern browser (phone or PC must be on same network).
4. Enter the ESP32 IP and click Connect.
5. Use slider or quick buttons to move the servo.

### Supported Text Commands (raw WebSocket messages)
- `open` / `servo open` → 90°
- `close` / `servo close` → 0°
- `middle` / `servo middle` → 45°
- `servo <angle>` (0–180) → moves to specified angle

## Project Structure
```
wifitest/
├── wifitest.ino              # ESP32 firmware (WebSocket + servo logic)
├── esp32_controller.html     # Standalone Web UI client
├── README.md                 # Documentation
└── .gitignore                # Ignore patterns for GitHub
```
Consider adding a `web/` folder if expanding front-end assets in the future.

## Extending
- Host the HTML page from ESP32 (SPIFFS/LittleFS) instead of a separate device.
- Add authentication or a simple token if used on shared networks.
- Replace raw string parsing with a small JSON protocol.
- Add feedback (e.g., current servo angle broadcast) from device to clients.

## Security Notes
- No authentication; use only on trusted LAN.
- WiFi credentials are hardcoded; refactor before public release.
- WebSocket is unencrypted (ws://); for WAN usage consider TLS (wss://) with additional tooling.

## License
No license selected yet. Common choices:
- MIT: Permissive, simple.
- Apache-2.0: Adds explicit patent grant.
- GPLv3: Copyleft; derivatives must remain open.

Let me know which license you prefer and I can add the file.

## GitHub Setup
From this directory:
```powershell
git init
git add .
git commit -m "Initial commit: ESP32 WebSocket Servo Controller"
git branch -M main
git remote add origin https://github.com/<your-username>/<repo-name>.git
git push -u origin main
```

## Troubleshooting
| Issue | Hint |
|-------|------|
| Servo jitter | Use separate power supply; add decoupling capacitor. |
| Cannot connect WebSocket | Check IP, verify same network, confirm port 81 open. |
| WiFi not connecting | Double-check SSID/password and 2.4GHz compatibility. |
| Browser says Disconnected | Inspect console (F12) for connection errors. |

## Acknowledgements
Uses ESP32 libraries: `WiFi`, `WebSocketsServer`, and `ESP32Servo`.

---
Feel free to request restructuring (e.g., PlatformIO migration or SPIFFS hosting) and I'll assist.
