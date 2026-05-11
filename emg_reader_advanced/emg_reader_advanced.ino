/*
 * ESP32 EMG Signal Reader - Advanced
 * Uses EMG_Config.h for configuration
 */

#include "EMG_Config.h"

// Signal processing buffers
float emgSignal[BUFFER_SIZE];
float filteredSignal[BUFFER_SIZE];
int writeIndex = 0;

// Baseline and threshold
float baselineValue = 0;
float activityThreshold = ACTIVITY_THRESHOLD; // from config

// Simple moving average filter
float maBuffer[MA_WINDOW];
int maIndex = 0;

// Peak detection
int lastPeakTime = 0;

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(1000);

  Serial.println("\n========================================");
  Serial.println("   ESP32 Advanced EMG Signal Reader");
  Serial.println("========================================");
  Serial.print("Pin: "); Serial.println(EMG_PIN);
  Serial.print("Sampling Rate: "); Serial.println(SAMPLING_RATE);
  Serial.println("========================================\n");

  analogReadResolution(ADC_RESOLUTION);
  #if defined(analogSetPinAttenuation)
    analogSetPinAttenuation(EMG_PIN, ADC_ATTENUATION);
  #else
    analogSetAttenuation(ADC_ATTENUATION);
  #endif

  for (int i = 0; i < MA_WINDOW; i++) maBuffer[i] = 0;

  // Calibrate baseline
  Serial.println("Calibrating baseline...");
  long sum = 0;
  for (int i = 0; i < BASELINE_SAMPLES; i++) {
    sum += analogRead(EMG_PIN);
    delay(10);
  }
  baselineValue = sum / (float)BASELINE_SAMPLES;
  Serial.print("Baseline established: ");
  Serial.println(baselineValue);

  Serial.println("\nStarting EMG acquisition...\n");
}

void loop() {
  static unsigned long lastTime = 0;
  unsigned long currentTime = millis();

  int rawValue = analogRead(EMG_PIN);
  float voltage = (rawValue / (float)ADC_MAX_VALUE) * ADC_VOLTAGE_RANGE;

  // moving average
  maBuffer[maIndex] = voltage;
  maIndex = (maIndex + 1) % MA_WINDOW;
  float sum = 0;
  for (int i = 0; i < MA_WINDOW; i++) sum += maBuffer[i];
  float filtered = sum / MA_WINDOW;

  float baselineRemoved = filtered - (baselineValue / (float)ADC_MAX_VALUE * ADC_VOLTAGE_RANGE);
  float absSignal = fabs(baselineRemoved);

  emgSignal[writeIndex] = voltage;
  filteredSignal[writeIndex] = filtered;
  writeIndex = (writeIndex + 1) % BUFFER_SIZE;

  bool isActive = absSignal > (activityThreshold / 1000.0);

  if (currentTime - lastTime >= PRINT_INTERVAL) {
    Serial.print(currentTime);
    Serial.print("\t");
    Serial.print(rawValue);
    Serial.print("\t");
    Serial.print(filtered, 3);
    Serial.print("\t");
    Serial.print(baselineRemoved, 3);
    Serial.print("\t");
    Serial.println(isActive ? "ACTIVE" : "Resting");
    lastTime = currentTime;
  }

  delayMicroseconds(SAMPLE_INTERVAL);
}
