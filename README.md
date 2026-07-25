# Ink → Matrix: AI Handwriting Recognition on ESP8266 LED Display

Draw a letter on your phone, get it recognized by on-device OCR in the browser, and watch it light up on a MAX7219 8x8 LED matrix — all over your local Wi-Fi network.

---

## Components Used

| Component | Notes |
|---|---|
| ESP8266 NodeMCU (ESP-12E) | Wi-Fi microcontroller, hosts the HTTP server |
| MAX7219 8x8 LED Dot Matrix Module | Single module (1 device / 8x8) |
| Jumper wires (Male-Female / Male-Male) | For matrix ↔ NodeMCU connections |
| Micro USB cable | Power + programming |
| Laptop | Runs Arduino IDE + local web server |
| Smartphone | Draws the letter via browser, connected to same network |
| Wi-Fi network or mobile hotspot | Must be **2.4GHz + WPA2** (see Wi-Fi section) |

---

## Circuit Connections (check the circuit_image.svg)

| MAX7219 Pin | NodeMCU Pin |
|---|---|
| VCC | 5V (Vin) — **not 3.3V** |
| GND | GND |
| DIN | D7 (GPIO13) |
| CS  | D8 (GPIO15) |
| CLK | D5 (GPIO14) |

---

## 1. Arduino IDE Setup (Ubuntu)

```bash
sudo apt update
sudo apt install arduino
# OR (recommended) latest Arduino IDE 2.x:
wget https://downloads.arduino.cc/arduino-ide/arduino-ide_latest_Linux_64bit.AppImage
chmod +x arduino-ide_latest_Linux_64bit.AppImage
./arduino-ide_latest_Linux_64bit.AppImage
```

**Add ESP8266 board support:**
1. File → Preferences → Additional Board URLs:
   ```
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
2. Tools → Board → Board Manager → search **esp8266** → Install
3. Tools → Board → select **NodeMCU 1.0 (ESP-12E Module)**

**Enable serial port access:**
```bash
sudo usermod -a -G dialout $USER
```
Log out and log back in (reboot).

**Install required libraries** (Library Manager):
- `MD_MAX72XX` (by majicDesigns)
- `MD_Parola` (by majicDesigns) — optional, only if using Parola-based text scrolling

---

## 2. Wi-Fi Requirements (Critical for Connection Success)

The ESP8266 has strict Wi-Fi limitations. Before flashing, confirm your network meets **all** of these:

| Requirement | Why |
|---|---|
| **2.4GHz band** | ESP8266 **cannot** connect to 5GHz networks at all |
| **WPA2 security** (not WPA3) | ESP8266 does not support WPA3; use WPA2-only or mixed mode |
| **SSID with no unusual symbols** | Stick to letters/numbers if possible to avoid parsing issues |
| **Hotspot broadcasting before ESP boots** | If using a phone hotspot, turn it on and wait ~10–15 seconds before powering/resetting the ESP |

In `esp_matrix_font_A-Z.ino`, set your credentials:
```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

**Diagnosing connection failures:**
The sketch prints a status code if it fails to connect within ~10 seconds:
- `1` → SSID not found (wrong name, or not on 2.4GHz)
- `4` → Wrong password
- `6` → Connection rejected

Open **Serial Monitor at 115200 baud** after uploading and pressing the reset button to see connection progress and the ESP's IP address once connected.

---

## 3. Flashing the ESP8266

1. Open `esp_matrix_font_A-Z.ino` in Arduino IDE.
2. Fill in your `ssid` and `password`.
3. Select **Tools → Board → NodeMCU 1.0 (ESP-12E Module)**.
4. Select the correct **Port** (e.g. `/dev/ttyUSB0`).
5. Click **Upload**.
6. Open **Serial Monitor**, set baud rate to **115200**.
7. Press the physical **reset** button on the NodeMCU.
8. Wait for either:
   - `Connected. IP: 192.168.x.x` → note this IP, you'll need it later, **or**
   - `FAILED. Status code: N` → revisit the Wi-Fi Requirements section above.

---

## 4. Hosting & Opening the Webpage on Your Phone

The drawing canvas (`handwriting.html`) runs in the browser and uses Tesseract.js (OCR) to recognize the letter, then sends it to the ESP8266 over HTTP.

**Step-by-step:**

1. On your **laptop**, place `handwriting.html` in a folder and open a terminal there.
2. Start a simple local web server:
   ```bash
   python3 -m http.server 8000
   ```
3. Find your laptop's local IP address:
   ```bash
   hostname -I
   ```
   (Note the IP that looks like `192.168.x.x`)
4. Ensure your **phone and laptop are on the same network** as the ESP8266 (same Wi-Fi/hotspot).
5. On your phone's browser, navigate to:
   ```
   http://<laptop-ip>:8000/handwriting.html
   ```
6. The Ink → Matrix canvas page should load.

---

## 5. Using the App

1. **Draw** a single bold, centered letter on the canvas.
2. Tap **Recognize** — Tesseract.js (OCR) processes the drawing and displays the recognized letter.
3. Enter the **ESP8266's IP address** (from Serial Monitor) into the "ESP IP" field.
4. Tap **Send to Matrix** — this sends a request to:
   ```
   http://<esp-ip>/char?c=<letter>
   ```
5. The recognized letter should now appear on the MAX7219 matrix.
6. Tap **Clear** to reset the canvas and draw the next letter.

---

## 6. Troubleshooting

| Symptom | Likely Cause | Fix |
|---|---|---|
| Endless dots in Serial Monitor | Wi-Fi not connecting | Check 2.4GHz/WPA2, verify SSID/password, try hotspot test |
| Garbled text in Serial Monitor | Baud rate mismatch | Match Serial Monitor baud to `Serial.begin()` value (115200) |
| `could not open port` on upload | Missing serial permissions | `sudo usermod -a -G dialout $USER`, then log out/in |
| Matrix shows nothing at all | Wiring or power issue | Check 5V VCC, shared GND, re-seat DIN/CS/CLK |
| Matrix shows only partial/garbled pattern | Loose connection or DIN/CLK swapped | Re-seat all jumpers; run MD_MAX72XX's built-in hardware test example to isolate wiring vs. code |
| Webpage can't reach ESP ("could not reach ESP") | Different networks, or missing CORS header | Ensure phone/ESP share network; confirm `Access-Control-Allow-Origin` header is present in ESP code |
| OCR not recognizing correctly | Letter too small/thin | Draw bigger, bolder, and centered in the canvas |

---

## Project Structure

```
├── esp_matrix_font_A-Z.ino   # ESP8266 sketch: Wi-Fi, HTTP server, 8x8 bitmap font A-Z
├── handwriting.html           # Phone-facing canvas + OCR + sender webpage
└── README.md                  # This file
```

---

## Future Improvements

- Extend bitmap font to include digits 0-9
- Add scrolling/animation for multi-character words
- Persist last-used ESP IP in the webpage (requires backend, since browser storage APIs aren't used here)
- Replace Tesseract.js with a lightweight custom-trained model for faster, more accurate single-character recognition
