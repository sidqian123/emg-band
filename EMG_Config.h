/*
 * EMG_Config.h
 * Centralized configuration for EMG reader sketches
 * Modify this file to customize behavior without editing main code
 */

#ifndef EMG_CONFIG_H
#define EMG_CONFIG_H

// ============================================================================
// PIN CONFIGURATION
// ============================================================================
#define EMG_PIN 34              // GPIO 34 (ADC) - DO NOT CHANGE unless pin moved

// ============================================================================
// SERIAL CONFIGURATION
// ============================================================================
#define SERIAL_BAUD 115200      // Serial communication speed
#define SERIAL_WAIT_TIME 1000   // ms to wait for serial connection

// ============================================================================
// ADC CONFIGURATION
// ============================================================================
#define ADC_RESOLUTION 12       // 12-bit = 0-4095 levels
#define ADC_ATTENUATION ADC_11db // ADC_11db = 0-3.3V range
#define ADC_MAX_VALUE 4095      // Maximum ADC value (12-bit)
#define ADC_VOLTAGE_RANGE 3.3   // Voltage range in volts

// ============================================================================
// SAMPLING CONFIGURATION
// ============================================================================
#define SAMPLING_RATE 1000      // Hz (samples per second)
#define SAMPLE_INTERVAL 1000    // microseconds (1000000 / SAMPLING_RATE)
#define BUFFER_SIZE 256         // Ring buffer size in samples

// ============================================================================
// FILTER CONFIGURATION (Advanced mode)
// ============================================================================
#define MA_WINDOW 5             // Moving average window size
                                // Increase (5-15) for more smoothing
                                // Decrease (2-5) for faster response

// ============================================================================
// ACTIVITY DETECTION
// ============================================================================
#define BASELINE_SAMPLES 100    // Number of samples for baseline calibration
#define ACTIVITY_THRESHOLD 100  // Threshold for activity detection
                                // Lower values = higher sensitivity
                                // Range: 50-150 typical
#define PEAK_INTERVAL 50        // Minimum milliseconds between peaks

// ============================================================================
// CALIBRATION & THRESHOLDS
// ============================================================================

// Signal characteristics
#define RESTING_MIN 2000        // Typical resting minimum ADC value
#define RESTING_MAX 2200        // Typical resting maximum ADC value
#define RESTING_MID 2100        // Typical resting midpoint

// Debug output
#define DEBUG_MODE true         // Set false to disable debug output
#define PRINT_INTERVAL 100      // Print data every N milliseconds
#define PRINT_ALL_SAMPLES false // true = print every sample, false = decimated

// ============================================================================
// FEATURE SELECTION
// ============================================================================

// Enable/disable features to save memory
#define ENABLE_RMS true             // Root Mean Square calculation
#define ENABLE_PEAK_DETECTION true  // Peak detection
#define ENABLE_BASELINE_REMOVE true // Baseline removal

// ============================================================================
// CALIBRATION FUNCTION
// ============================================================================

// Get baseline value
inline float getBaselineVoltage() {
    long sum = 0;
    for (int i = 0; i < BASELINE_SAMPLES; i++) {
        sum += analogRead(EMG_PIN);
        delay(10);
    }
    float rawBaseline = sum / (float)BASELINE_SAMPLES;
    return (rawBaseline / ADC_MAX_VALUE) * ADC_VOLTAGE_RANGE;
}

// Convert ADC value to voltage
inline float adcToVoltage(int adcValue) {
    return (adcValue / (float)ADC_MAX_VALUE) * ADC_VOLTAGE_RANGE;
}

// Convert voltage to ADC value
inline int voltageToAdc(float voltage) {
    return (voltage / ADC_VOLTAGE_RANGE) * ADC_MAX_VALUE;
}

// Check if muscle is active
inline bool isMusclActive(float signal, float threshold) {
    return abs(signal) > (threshold / 1000.0);
}

// ============================================================================
// END OF CONFIGURATION
// ============================================================================

#endif // EMG_CONFIG_H

/*
 * USAGE IN CODE:
 * 
 * Include this file at the top of your sketch:
 * #include "EMG_Config.h"
 * 
 * Then use configuration constants:
 * 
 *   // In setup()
 *   Serial.begin(SERIAL_BAUD);
 *   analogReadResolution(ADC_RESOLUTION);
 *   
 *   // In loop()
 *   int raw = analogRead(EMG_PIN);
 *   float voltage = adcToVoltage(raw);
 *   bool active = isMusclActive(voltage, ACTIVITY_THRESHOLD);
 */
