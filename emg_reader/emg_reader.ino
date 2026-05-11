/*
 * ESP32 EMG Signal Reader (Basic)
 * Uses EMG_Config.h for configuration
 */

#include "EMG_Config.h"

// Signal processing
int emgBuffer[BUFFER_SIZE];
int bufferIndex = 0;
int samplesCollected = 0;

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(1000);

  Serial.println("\n\n=================================");
  Serial.println("ESP32 EMG Signal Reader (Basic)");
  Serial.print("GPIO Pin: "); Serial.println(EMG_PIN);
  Serial.println("=================================\n");

  // Configure ADC
  analogReadResolution(ADC_RESOLUTION);
  // Set ADC attenuation for the pin
  #if defined(analogSetPinAttenuation)
    analogSetPinAttenuation(EMG_PIN, ADC_ATTENUATION);
  #else
    analogSetAttenuation(ADC_ATTENUATION);
  #endif

  Serial.println("ADC configured successfully!");
  Serial.println("Starting EMG signal acquisition...\n");
}

void loop() {
  static unsigned long lastPrintTime = 0;

  // Read raw ADC value
  int rawValue = analogRead(EMG_PIN);

  // Convert to voltage using helper
  float voltage = adcToVoltage(rawValue);

  // Store in buffer for processing
  emgBuffer[bufferIndex] = rawValue;
  bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;
  if (samplesCollected < BUFFER_SIZE) {
    samplesCollected++;
  }

  // Calculate simple statistics
  int minValue = emgBuffer[0];
  int maxValue = emgBuffer[0];
  long sum = 0;
  for (int i = 0; i < samplesCollected; i++) {
    int v = emgBuffer[i];
    if (v < minValue) minValue = v;
    if (v > maxValue) maxValue = v;
    sum += v;
  }
  int avgValue = samplesCollected > 0 ? (int)(sum / samplesCollected) : 0;

  // Print at a human-readable rate so the serial link does not overflow
  unsigned long now = millis();
  if (now - lastPrintTime >= PRINT_INTERVAL) {
    Serial.print("Raw: ");
    Serial.print(rawValue);
    Serial.print(" | Voltage: ");
    Serial.print(voltage, 3);
    Serial.print("V | Min: ");
    Serial.print(minValue);
    Serial.print(" | Max: ");
    Serial.print(maxValue);
    Serial.print(" | Avg: ");
    Serial.print(avgValue);
    Serial.println();
    lastPrintTime = now;
  }

  delayMicroseconds(SAMPLE_INTERVAL);
}
