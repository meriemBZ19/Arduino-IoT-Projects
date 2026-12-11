// =======================================================
// CW2: Real-Time Data Processing
// Arduino Uno + DHT22 Temperature Sensor
//
// Features:
// 1. Reads temperature every second
// 2. Stores 10 temperature readings
// 3. Calculates minimum temperature
// 4. Calculates maximum temperature
// 5. Calculates average temperature
// 6. Calculates standard deviation
// =======================================================

#include "DHT.h"    // Include DHT sensor library
#define DHTPIN 2 // Define the Arduino pin connected to the DHT22 sensor
#define DHTTYPE DHT22// Define sensor type

DHT dht(DHTPIN, DHTTYPE); // Create DHT sensor object
float readings[10]; // Array to store 10 temperature readings
int index = 0;// Keeps track of the current position in the array

// =======================================================
// Setup Function
// Runs once when Arduino starts
// =======================================================
void setup() {

  Serial.begin(9600); // Start Serial Monitor communication
  dht.begin(); // Initialize the DHT22 sensor
}


// =======================================================
// Main Loop
// Runs continuously
// =======================================================
void loop() {

  float temp = dht.readTemperature();  // Read current temperature from DHT22 sensor

  // Check if sensor reading failed
  if (isnan(temp)) {

    // Display error message
    Serial.println("Failed to read from DHT sensor!");

    return;
  }

  // Display current temperature
  Serial.print("Temp: ");
  Serial.println(temp);

  // Store temperature reading in array
  readings[index] = temp;

  // Move to next array position
  index++;

  // =====================================================
  // When 10 readings have been collected
  // Perform statistical calculations
  // =====================================================
  if (index == 10) {

    // Variable to store total sum
    float sum = 0;

    // Assume first value is minimum and maximum
    float minVal = readings[0];
    float maxVal = readings[0];
    
    // Loop through all readings
    for (int i = 0; i < 10; i++) {

      // Add reading to total sum
      sum += readings[i];

      // Find minimum temperature
      if (readings[i] < minVal)
        minVal = readings[i];

      // Find maximum temperature
      if (readings[i] > maxVal)
        maxVal = readings[i];
    }
    // Calculate average temperature
    float avg = sum / 10;

    // ===================================================
    // Standard Deviation Calculation
    // ===================================================

    // Variable to store variance
    float variance = 0;

    // Calculate squared differences
    for (int i = 0; i < 10; i++) {

      variance += pow(readings[i] - avg, 2);
    }

    // Calculate standard deviation
    float stddev = sqrt(variance / 10);

    // ===================================================
    // Display Results
    // ===================================================

    Serial.print("Min: ");
    Serial.println(minVal);

    Serial.print("Max: ");
    Serial.println(maxVal);

    Serial.print("Avg: ");
    Serial.println(avg);

    Serial.print("StdDev: ");
    Serial.println(stddev);

    // Reset index to start collecting
    // a new set of 10 readings
    index = 0;
  }

  // Wait 1 second before next reading
  delay(1000);
}