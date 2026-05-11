# ESP32 EMG Signal Reader

Code for reading EMG (Electromyography) signals from an Advanced Technologies Muscle Sensor 3.0 using an ESP32 microcontroller.

## Hardware Setup

### Connections
```
Muscle Sensor 3.0        ESP32
─────────────────        ─────
VCC                  →   3.3V
GND                  →   GND
Signal Output        →   GPIO 34 (ADC)
```

### Pin Details
- **GPIO 34**: Analog input pin, connected to ADC1_CH6
- **Voltage Range**: 0-3.3V
- **ADC Resolution**: 12-bit (0-4095 levels)

## Files Included

### 1. `emg_reader.ino` - Basic Version
Simple EMG signal acquisition with:
- Raw ADC value reading
- Voltage conversion (0-3.3V)
- Running statistics (min, max, average)
- Output via Serial Monitor at 115200 baud

**Use this for**: Getting started, basic signal monitoring

### 2. `emg_reader_advanced.ino` - Advanced Version
Professional EMG analysis with:
- Digital moving average filtering
- Baseline removal/calibration
- Muscle activity detection
- RMS (Root Mean Square) calculation
- Peak detection
- Real-time serial output

**Use this for**: Gesture recognition, muscle activity monitoring, advanced analysis

## Installation & Usage

### 1. Install Arduino IDE
- Download from: https://www.arduino.cc/en/software

### 2. Add ESP32 Board Support
- Open Arduino IDE
- Go to: File → Preferences
- Add to "Additional Board Manager URLs": 
  ```
  https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
  ```
- Go to: Tools → Board Manager
- Search for "ESP32"
- Install "esp32 by Espressif Systems"

### 3. Select Your ESP32 Board
- Tools → Board → ESP32 Arduino → "ESP32 Dev Module"
- Tools → Port → Select your COM port

### 4. Upload Code
- Open `emg_reader.ino` or `emg_reader_advanced.ino`
- Click Upload button
- Wait for "Hard resetting via RTS pin..." message

### 5. Monitor Signals
- Tools → Serial Monitor
- Set baud rate to **115200**
- You should see EMG signal readings

## Calibration Guide

### For Basic Version
No calibration needed - readings start immediately. Monitor the range of raw values to understand your sensor's response.

### For Advanced Version
1. **Baseline Calibration**: 
   - Keep the muscle relaxed
   - Device automatically calibrates baseline from first 100 samples
   - Watch Serial Monitor for "Baseline established" message

2. **Activity Threshold Adjustment**:
   - Find `activityThreshold = 100;` line (around line 27)
   - Increase to reduce false positives (values: 50-150)
   - Decrease to increase sensitivity
   - Test different values based on your muscle activity

## Output Format (Advanced Version)

```
Time(ms)  Raw   Filtered  Baseline-Removed  Activity
100       1850  1.23      -0.156            Resting
200       1920  1.28      -0.101            ACTIVE
300       2050  1.35      -0.034            ACTIVE
```

- **Time(ms)**: Milliseconds since startup
- **Raw**: Raw ADC value (0-4095)
- **Filtered**: Filtered voltage (0-3.3V)
- **Baseline-Removed**: Signal with baseline subtracted (useful for activity detection)
- **Activity**: "ACTIVE" when muscle engagement detected, "Resting" otherwise

## Troubleshooting

### No Signal / All Zeros
- Check GPIO 34 connection
- Verify sensor has power (check VCC)
- Check GND connection
- Verify ADC pin is not shorted to GND

### Noisy Signal
- Ensure good ground connection
- Keep sensor cable away from power cables
- Add 0.1µF capacitor between signal and GND at sensor

### Unstable Readings
- Check for loose connections
- Add ferrite choke to USB cable
- Increase MA_WINDOW in advanced version (up to 10)

### Can't Upload
- Check COM port selection
- Try different USB cable
- Hold BOOT button during upload if needed

## Sensor Specifications Reference

**Advanced Technologies Muscle Sensor 3.0**
- Voltage Output: 0-3.3V
- Output Type: Analog
- Frequency Response: DC-100Hz (typical EMG range)
- Operating Voltage: 5V or 3.3V
- Output Signal Characteristics: AC biased with DC offset

## Code Modifications

### Change Sampling Rate
Edit in advanced version (line ~14):
```cpp
const float SAMPLING_RATE = 1000.0; // Change to 500, 2000, etc.
const int SAMPLE_INTERVAL = 1000;   // 1000000 / SAMPLING_RATE
```

### Change Filter Window Size
Edit in advanced version (line ~22):
```cpp
const int MA_WINDOW = 5; // Increase for more smoothing (5-15 typical)
```

### Change Baseline Calibration Samples
Edit in advanced version (line ~71):
```cpp
for (int i = 0; i < 100; i++) { // Change 100 to desired sample count
```

## Next Steps

1. **Data Logging**: Add SD card for storing EMG data
2. **WiFi Transmission**: Send data to cloud for analysis
3. **Gesture Recognition**: Train model to recognize muscle patterns
4. **Real-time Visualization**: Use Processing or Python + Matplotlib
5. **Machine Learning**: Classify muscle activation states

## References

- ESP32 ADC Docs: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/adc.html
- EMG Signal Processing: https://en.wikipedia.org/wiki/Electromyography
- Arduino ESP32: https://docs.arduino.cc/hardware/esp32

## License
Free to use and modify for your projects.

## Support
For issues, verify:
- ✓ GPIO 34 connected to sensor signal
- ✓ GND connection solid
- ✓ 3.3V supply to sensor
- ✓ Serial monitor at 115200 baud
- ✓ ESP32 board selected correctly
