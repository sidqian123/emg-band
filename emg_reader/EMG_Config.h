// Local copy of EMG_Config for the emg_reader sketch
#ifndef EMG_CONFIG_H
#define EMG_CONFIG_H

// Pin configuration
#define EMG_PIN 34

// Serial
#define SERIAL_BAUD 115200

// ADC
#define ADC_RESOLUTION 12
#define ADC_ATTENUATION ADC_11db
#define ADC_MAX_VALUE 4095
#define ADC_VOLTAGE_RANGE 3.3

// Sampling
#define SAMPLING_RATE 1000
#define SAMPLE_INTERVAL 1000
#define BUFFER_SIZE 100
#define PRINT_INTERVAL 100

// Helpers
inline float adcToVoltage(int adcValue) {
  return (adcValue / (float)ADC_MAX_VALUE) * ADC_VOLTAGE_RANGE;
}

#endif // EMG_CONFIG_H
