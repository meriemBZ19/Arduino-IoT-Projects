int ldrPin = A0;
int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int lightValue = analogRead(ldrPin);

  Serial.println(lightValue);

  if (lightValue < 500) {
    digitalWrite(ledPin, HIGH); // Dark -> LED ON
  } else {
    digitalWrite(ledPin, LOW);  // Bright -> LED OFF
  }

  delay(200);
}