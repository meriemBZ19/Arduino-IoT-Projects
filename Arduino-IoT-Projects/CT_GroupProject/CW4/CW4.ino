#include <Arduino.h>
#include "sha256.h"   // From Arduino-SHA-256 library

Sha256 hasher;   // Create an object of type Sha256

void setup() {
  Serial.begin(9600);

  const char* input = "helloooMeriem";

  // Initialize the hasher
  hasher.init();

  // Feed the input string into the hash
  hasher.print(input);

  // Get the result (32 bytes)
  uint8_t* hash = hasher.result();

  Serial.print("Input: ");
  Serial.println(input);

  Serial.print("SHA256 Hash: ");

  for (int i = 0; i < 32; i++) {
    if (hash[i] < 16) 
    Serial.print("0"); // Leading zero for single hex digit
    Serial.print(hash[i], HEX);
  }
  
  Serial.println();
}

void loop() {
  // Nothing here — runs once
}
