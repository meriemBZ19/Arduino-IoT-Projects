/*
 * ============================================================
 *  CW1: Automatic Lighting System
 *  Course  : 5COM2004
 *  Hardware: Arduino Uno R3, Photocell (LDR), LED, Resistors
 * ============================================================
 *
 * CIRCUIT WIRING:
 *   Photocell (LDR) Voltage Divider:
 *     - One leg of LDR  → 5V
 *     - Other leg of LDR → A0  AND  → 10kΩ resistor → GND
 *
 *   LED:
 *     - Anode  (+) → 220Ω resistor → Digital Pin 9
 *     - Cathode(-) → GND
 *
 * BEHAVIOUR:
 *   - Reads analogue value (0–1023) from LDR on A0
 *   - Converts reading to voltage (0–5 V)
 *   - Turns LED ON  when light level is BELOW threshold (dark)
 *   - Turns LED OFF when light level is ABOVE threshold (bright)
 *   - Prints sensor data to Serial Monitor every 500 ms
 * ============================================================
 */

// ── Pin Definitions ──────────────────────────────────────────
const int LDR_PIN  = A0;   // Analogue input  – photocell
const int LED_PIN  = 9;    // Digital output  – LED

// ── Configuration ────────────────────────────────────────────
/*
 * DARKNESS_THRESHOLD
 * Analogue range : 0 (pitch black) → 1023 (full light)
 * In a voltage-divider with a 10 kΩ pull-down:
 *   • bright room  → LDR resistance low  → A0 voltage HIGH → high reading
 *   • dark room    → LDR resistance high → A0 voltage LOW  → low reading
 *
 * Adjust DARKNESS_THRESHOLD to suit your ambient light conditions.
 * Default 400 works well indoors; raise it for brighter environments.
 */
const int   DARKNESS_THRESHOLD = 400;
const float REFERENCE_VOLTAGE  = 5.0;   // Arduino Uno reference (V)
const int   ADC_RESOLUTION     = 1023;  // 10-bit ADC max value
const int   PRINT_INTERVAL_MS  = 500;   // Serial print period (ms)

// ── Global State ─────────────────────────────────────────────
unsigned long lastPrintTime = 0;

// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("============================================");
  Serial.println("  CW1 – Automatic Lighting System READY");
  Serial.println("============================================");
  Serial.println("Threshold: " + String(DARKNESS_THRESHOLD) +
                 "  (values below = DARK)");
  Serial.println("--------------------------------------------");
  Serial.println("Analogue | Voltage (V) | Light State | LED");
  Serial.println("--------------------------------------------");
}

// ─────────────────────────────────────────────────────────────
void loop() {
  // 1. Read sensor
  int   rawValue = analogRead(LDR_PIN);
  float voltage  = (rawValue / (float)ADC_RESOLUTION) * REFERENCE_VOLTAGE;

  // 2. Determine light state and drive LED
  bool isDark = (rawValue < DARKNESS_THRESHOLD);
  digitalWrite(LED_PIN, isDark ? HIGH : LOW);

  // 3. Print to Serial Monitor at regular intervals
  unsigned long now = millis();
  if (now - lastPrintTime >= PRINT_INTERVAL_MS) {
    lastPrintTime = now;

    // Build a neatly formatted output line
    Serial.print("  ");
    Serial.print(rawValue);
    printSpaces(7 - digitCount(rawValue));   // right-align in 7 chars

    Serial.print("| ");
    Serial.print(voltage, 3);
    Serial.print(" V      | ");

    if (isDark) {
      Serial.print("DARK       | ON");
    } else {
      Serial.print("BRIGHT     | OFF");
    }
    Serial.println();
  }
}

// ── Helper: count decimal digits ─────────────────────────────
int digitCount(int n) {
  if (n == 0) return 1;
  int count = 0;
  while (n > 0) { n /= 10; count++; }
  return count;
}

// ── Helper: print padding spaces ─────────────────────────────
void printSpaces(int n) {
  for (int i = 0; i < n; i++) Serial.print(' ');
}
