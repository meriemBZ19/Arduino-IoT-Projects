// =======================================================
// CW6: Intrusion Detection System
// Arduino Uno + PIR Motion Sensor + RGB LED
//
// Features:
// 1. Detects motion using PIR sensor
// 2. Uses Interrupt Service Routine (ISR)
// 3. Generates a random RGB colour
// 4. Keeps LED ON for 10 seconds
// 5. Displays status messages in Serial Monitor
// =======================================================

// PIR sensor connected to interrupt pin D2
const int pirPin = 2;

// RGB LED pins
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

// Flag variable set by ISR when motion is detected
volatile bool motionDetected = false;

// Stores the time when motion is detected
volatile unsigned long motionTime = 0;

// =======================================================
// Interrupt Service Routine (ISR)
// Runs automatically whenever motion is detected
// =======================================================
void motionISR()
{
  // Set motion flag to TRUE
  motionDetected = true;

  // Record current time in milliseconds
  motionTime = millis();
}

// =======================================================
// Setup Function
// Runs once when Arduino starts
// =======================================================
void setup()
{
  // PIR sensor input
  pinMode(pirPin, INPUT);

  // RGB LED outputs
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  // Start Serial Monitor
  Serial.begin(9600);

  // Create random seed for random colours
  randomSeed(analogRead(A0));

  // Attach interrupt to PIR sensor
  // Trigger ISR when PIR output changes from LOW to HIGH
  attachInterrupt(
    digitalPinToInterrupt(pirPin),
    motionISR,
    RISING
  );
  // Initial status messages
  Serial.println("=================================");
  Serial.println("Intrusion Detection System Ready");
  Serial.println("Waiting for motion...");
  Serial.println("=================================");
}

// =======================================================
// Main Loop
// Repeats continuously
// =======================================================
void loop()
{
  // Check if motion was detected by ISR
  if (motionDetected)
  {
    // Reset flag
    motionDetected = false;

    // Display detection message
    Serial.println("Motion Detected!");

    // Generate random RGB values
    int r = random(0, 256);
    int g = random(0, 256);
    int b = random(0, 256);

    // Apply random colour to RGB LED
    analogWrite(redPin, r);
    analogWrite(greenPin, g);
    analogWrite(bluePin, b);

    // Display generated RGB values
    Serial.print("RGB Colour -> ");
    Serial.print("R = ");
    Serial.print(r);

    Serial.print("  G = ");
    Serial.print(g);

    Serial.print("  B = ");
    Serial.println(b);

    // Inform user LED will remain ON
    Serial.println("LED ON for 10 seconds");
  }
  // =====================================================
  // Timer Processing
  // Turn off LED after 10 seconds
  // =====================================================
  if (motionTime > 0)
  {
    // Check if 10 seconds have passed
    if (millis() - motionTime >= 10000)
    {
      // Turn off RGB LED
      analogWrite(redPin, 0);
      analogWrite(greenPin, 0);
      analogWrite(bluePin, 0);

      // Reset timer
      motionTime = 0;

      // Display status messages
      Serial.println("10 seconds completed");
      Serial.println("LED OFF");
      Serial.println("Waiting for motion...");
      Serial.println("---------------------------------");
    }
  }
}