# Quick Reference Guide

## Quick Setup Steps

### 1. Wiring Checklist
- [ ] Sensor VCC → ESP32 3.3V
- [ ] Sensor GND → ESP32 GND  
- [ ] Sensor Signal → ESP32 GPIO 34
- [ ] USB cable from ESP32 to computer

### 2. Arduino IDE Setup (First Time)
1. Install Arduino IDE
2. Add ESP32: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
3. Tools → Board → "ESP32 Dev Module"
4. Select correct COM port
5. Upload `emg_reader.ino`

### 3. Monitor Signals
- Tools → Serial Monitor
- Baud Rate: **115200**
- You should see data streaming

## Common Issues & Solutions

| Problem | Cause | Solution |
|---------|-------|----------|
| Nothing appears | Wrong COM port | Check Device Manager, select correct port |
| All zeros | Disconnected sensor | Check GPIO 34 connection, verify power |
| Garbage characters | Wrong baud rate | Set to 115200 in Serial Monitor |
| Unstable readings | Poor connection | Resolder connections, add bypass capacitor |
| Compilation error | Wrong board | Select "ESP32 Dev Module" from Tools |
| Can't upload | USB issues | Try different cable, hold BOOT button |

## Typical Signal Ranges

| State | Raw Value | Voltage |
|-------|-----------|---------|
| Resting | 2000-2200 | ~1.6-1.8V |
| Light Activity | 2200-2500 | ~1.8-2.0V |
| Strong Contraction | 2500+ | ~2.0+V |

## Finding Your COM Port

### Windows
1. Device Manager → Ports (COM & LPT)
2. Look for "USB Serial Device" or "Silicon Labs CP210x"
3. Note the COM port number (e.g., COM3, COM5)

### Mac
```bash
ls /dev/tty.usb*
ls /dev/cu.usb*
# Or
ls /dev/tty.wch*
```

### Linux
```bash
ls /dev/ttyUSB*
# Or
ls /dev/ttyACM*
```

## Sensor Specifications

- **Type**: Electromyography (EMG) sensor
- **Output**: Analog voltage 0-3.3V
- **Typical Frequency**: 5-500 Hz (muscle activity range)
- **Impedance**: ~1kΩ
- **Common Manufacturers**: Advancer Technologies, Muscle Sensor v3, etc.

## Code Selection Guide

| Use Case | Code | Features |
|----------|------|----------|
| Just getting started | `emg_reader.ino` | Simple, minimal code |
| Gesture recognition | `emg_reader_advanced.ino` | Filtering, baseline removal, activity detection |
| Real-time visualization | `emg_plotter.py` | Plot signals on PC |
| Data logging | Add SD card code | Not included, DIY modification |

## Calibration Tips

1. **For `emg_reader_advanced.ino`**:
   - Muscle fully relaxed during baseline calibration (first 100 samples)
   - Watch Serial Monitor for "Baseline established"
   - Activity threshold adjusts sensitivity (100 = default)

2. **Testing Activity Detection**:
   - Relax muscle → should see "Resting"
   - Flex muscle → should see "ACTIVE"
   - Adjust `activityThreshold` if needed (50-150 range)

## Next Steps

### Level 1: Basic Monitoring
- ✓ Read raw EMG signal
- ✓ Monitor via Serial
- ✓ View data in Serial Monitor

### Level 2: Signal Processing
- ✓ Filter noisy signal
- ✓ Remove baseline drift
- ✓ Detect muscle activation
- ✓ Calculate RMS values

### Level 3: Advanced Features
- Add multiple sensors (GPIO 35, 36, 39)
- Real-time plotting via Python
- Machine learning classification
- WiFi data transmission
- SD card data logging

## Resources

- **Arduino IDE**: https://www.arduino.cc/
- **ESP32 Docs**: https://docs.espressif.com/
- **EMG Signal Processing**: https://en.wikipedia.org/wiki/Electromyography
- **Sensor Datasheet**: Search "Advancer Technologies Muscle Sensor v3"

## If Code Doesn't Work

### Diagnostic Steps:
1. Verify all connections with multimeter
2. Test GPIO 34: `digitalWrite(34, HIGH)` should show on scope
3. Read raw ADC without filtering
4. Monitor baseline value - should be around 2000-2200
5. Check serial output format - matches expected data

### Test Code (Simple ADC Read):
```cpp
void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  Serial.println(analogRead(34));
  delay(100);
}
```

If this simple code works → problem is in processing code
If this doesn't work → problem is in hardware/connection

## Performance Tips

- **Sampling Rate**: 1000 Hz is standard, can go up to 5000 Hz on ESP32
- **Filtering**: Moving average (MA_WINDOW 5-10) is fast
- **Buffer Size**: 256 samples = ~256ms at 1kHz
- **Latency**: Minimal (<10ms) with current code

---

**Remember**: Always verify connections before troubleshooting code!
