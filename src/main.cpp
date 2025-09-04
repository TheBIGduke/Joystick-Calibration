#include <Arduino.h>

#define VRX_PIN 39 // ESP32 pin GPIO39 (ADC3) connected to VRX pin
#define VRY_PIN 36 // ESP32 pin GPIO36 (ADC0) connected to VRY pin

// These will be automatically calibrated
int CENTER_X_CALIBRATED = 2048; // Default center, will be updated
int CENTER_Y_CALIBRATED = 2048; // Default center, will be updated
#define MAX_X 4095
#define MAX_Y 4095

int valueX = 0; // to store the X-axis value
int valueY = 0; // to store the Y-axis value

void calibrateJoystick() {
  Serial.println("=== JOYSTICK CALIBRATION ===");
  Serial.println("Please center your joystick and keep it still...");
  Serial.println("Calibrating in 5 seconds...");
  
  // Countdown
  for(int i = 5; i > 0; i--) {
    Serial.println(String(i) + "...");
    delay(1000);
  }
  
  Serial.println("Calibrating... DO NOT MOVE THE JOYSTICK!");
  
  // Take many readings and average them for better accuracy
  long sumX = 0, sumY = 0;
  int samples = 100;
  
  for(int i = 0; i < samples; i++) {
    sumX += analogRead(VRY_PIN);
    sumY += analogRead(VRX_PIN);
    delay(20);
    if(i % 10 == 0) Serial.print(".");
  }
  Serial.println();
  
  CENTER_X_CALIBRATED = sumX / samples;
  CENTER_Y_CALIBRATED = sumY / samples;
  
  Serial.println("Calibration complete!");
  Serial.println("CENTER_X: " + String(CENTER_X_CALIBRATED));
  Serial.println("CENTER_Y: " + String(CENTER_Y_CALIBRATED));
  
  // Test the calibration
  Serial.println("\nTesting calibration (keep joystick centered):");
  for(int i = 0; i < 10; i++) {
    int testX = analogRead(VRY_PIN);
    int testY = analogRead(VRX_PIN);
    int mappedX = (testX - CENTER_X_CALIBRATED) * 1000 / MAX_X;
    int mappedY = (testY - CENTER_Y_CALIBRATED) * 1000 / MAX_Y;
    Serial.println("Raw(" + String(testX) + "," + String(testY) + ") -> Mapped(" + String(mappedX) + "," + String(mappedY) + ")");
    delay(200);
  }
  
  Serial.println("\n=== UPDATE YOUR CODE WITH THESE VALUES ===");
  Serial.println("#define CENTER_X " + String(CENTER_X_CALIBRATED));
  Serial.println("#define CENTER_Y " + String(CENTER_Y_CALIBRATED));
  Serial.println("===========================================\n");
  
  delay(2000);
}

void setup() {
  Serial.begin(9600);
  
  // Set the ADC attenuation to 11 dB (up to ~3.3V input)
  analogSetAttenuation(ADC_11db);
  
  delay(2000); // Give time to open Serial Monitor
  
  // Run calibration
  calibrateJoystick();
  
  Serial.println("Now testing with live joystick movement...");
  Serial.println("Move your joystick around to test the calibration:");
}

void loop() {
  // Read X and Y analog values
  int valueX = analogRead(VRY_PIN);
  int valueY = analogRead(VRX_PIN);
  
  // Map so center is 0, left/up is -100 and right/down is +100
  // Use calibrated center values
  valueX = (valueX - CENTER_X_CALIBRATED) * 1000 / MAX_X;
  valueY = (valueY - CENTER_Y_CALIBRATED) * 1000 / MAX_Y;
  
  // Apply custom deadzone
  const int deadzone = 15; // Increased for better stability
  if (abs(valueX) < deadzone) valueX = 0;
  if (abs(valueY) < deadzone) valueY = 0;
  
  // Print data to Serial Monitor
  Serial.print("x = ");
  Serial.print(valueX);
  Serial.print(", y = ");
  Serial.println(valueY);
  
  delay(200);
}