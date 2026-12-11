/*
 * ============================================================
 *  CW5: Power Saving – Deep Sleep with Touch-Pin Wake-Up
 *  Course  : 5COM2004
 *  Hardware: Arduino Uno R3, Jumper Wire (touch pin)
 * ============================================================
 *
 * CIRCUIT WIRING:
 *   Touch Pin:
 *     - One end of jumper wire → Digital Pin 2  (INT0 – hardware interrupt)
 *     - Other end left free to touch with finger (acts as antenna)
 *
 *   Internal pull-up resistor is enabled on Pin 2.
 *   Touching the wire pulls Pin 2 LOW through body capacitance /
 *   conductance, triggering the FALLING-edge interrupt.
 *
 * NOTE ON "DEEP SLEEP":
 *   The AVR ATmega328P (Arduino Uno) supports six sleep modes.
 *   SLEEP_MODE_PWR_DOWN is the deepest available – it stops all
 *   clocks and oscillators except the watchdog, cutting current
 *   from ~50 mA active to ~0.36 µA (datasheet, 5 V, 25 °C).
 *   Only INT0/INT1 level/edge interrupts (or WDT) can wake it.
 *   The Arduino core's avr/sleep.h library is used directly –
 *   no third-party library required.
 *
 * BEHAVIOUR:
 *   1. On boot, prints a welcome banner.
 *   2. Enters POWER-DOWN sleep immediately.
 *   3. Tap  (quick touch & release) → wakes up, prints status,
 *      waits 3 s, sleeps again.
 *   4. Hold (touch & hold ≥ 2 s)   → wakes up, calls the
 *      dedicated "hold" interrupt handler, prints a different
 *      message, waits 3 s, sleeps again.
 *   5. Cycle repeats indefinitely.
 *
 * LIBRARIES USED:
 *   avr/sleep.h   – built into the Arduino AVR toolchain
 *   avr/power.h   – disables peripheral clocks for extra saving
 *   avr/interrupt.h – sei() / cli() macros (included via Arduino.h)
 * ============================================================
 */

#include <avr/sleep.h>
#include <avr/power.h>

// ── Pin Definitions ──────────────────────────────────────────
const int TOUCH_PIN = 2;   // INT0 – must be pin 2 or 3 on Uno

// ── Configuration ────────────────────────────────────────────
const unsigned long HOLD_THRESHOLD_MS = 2000;  // 2 s = "hold"
const unsigned long AWAKE_DURATION_MS = 3000;  // stay awake 3 s

// ── Volatile flags (set inside ISR, read in main loop) ───────
volatile bool wakeFlag  = false;   // any wake event
volatile bool holdFlag  = false;   // hold event specifically

// ── Timestamps ───────────────────────────────────────────────
unsigned long touchStartTime = 0;
unsigned long wakeTime       = 0;

// ─────────────────────────────────────────────────────────────
//  Interrupt Service Routine – fires on FALLING edge of INT0
//  (Pin 2 pulled LOW by touch)
// ─────────────────────────────────────────────────────────────
ISR(INT0_vect) {
  wakeFlag      = true;
  touchStartTime = millis();   // record when touch started
}

// ─────────────────────────────────────────────────────────────
//  holdHandler – called from loop() when a hold is confirmed
// ─────────────────────────────────────────────────────────────
void holdHandler() {
  Serial.println(">>> HOLD DETECTED – Hold interrupt handler called!");
  Serial.println("    Long press action: performing extended wake task...");
  // ── Insert your hold-specific action here ──────────────────
  // e.g., toggle a mode, send data, blink an LED pattern, etc.
  // ───────────────────────────────────────────────────────────
}

// ─────────────────────────────────────────────────────────────
//  enterSleep – configure and enter POWER-DOWN mode
// ─────────────────────────────────────────────────────────────
void enterSleep() {
  Serial.println("\n[STATUS] Entering DEEP SLEEP (POWER-DOWN) mode...");
  Serial.println("         Touch the wire on Pin 2 to wake up.");
  Serial.flush();   // ensure all bytes transmitted before clock stops

  // Disable all peripheral clocks for maximum power saving
  power_adc_disable();
  power_spi_disable();
  power_twi_disable();
  power_timer1_disable();
  power_timer2_disable();
  // Keep Timer0 (millis) and USART (Serial) – re-enabled on wake

  // Configure INT0 to wake on FALLING edge
  EICRA = (EICRA & ~0x03) | 0x02;   // ISC01=1, ISC00=0 → FALLING
  EIMSK |= (1 << INT0);              // enable INT0

  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();

  sei();            // global interrupts ON  (required to wake)
  sleep_cpu();      // ← CPU halts here until interrupt fires

  // ── Execution resumes here after wake-up ──────────────────
  sleep_disable();

  // Re-enable peripherals
  power_all_enable();

  wakeTime = millis();
}

// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  while (!Serial) {}   // wait for Serial on boards that need it

  pinMode(TOUCH_PIN, INPUT_PULLUP);

  Serial.println("============================================");
  Serial.println("  CW5 – Power Saving with Touch Wake-Up");
  Serial.println("============================================");
  Serial.println("  TAP  (< 2 s) → standard wake");
  Serial.println("  HOLD (≥ 2 s) → extended interrupt handler");
  Serial.println("============================================");
  delay(2000);   // give user time to read banner
}

// ─────────────────────────────────────────────────────────────
void loop() {
  // Go to sleep; wake only via INT0 touch
  wakeFlag = false;
  holdFlag = false;
  enterSleep();

  // ── Post-wake processing ─────────────────────────────────
  Serial.println("\n[STATUS] AWAKE – system running.");

  // Wait until the finger is lifted to measure hold duration
  unsigned long holdStart = touchStartTime;
  while (digitalRead(TOUCH_PIN) == LOW) {
    delay(10);   // debounce polling
  }
  unsigned long holdDuration = millis() - holdStart;

  Serial.print("[STATUS] Touch duration: ");
  Serial.print(holdDuration);
  Serial.println(" ms");

  if (holdDuration >= HOLD_THRESHOLD_MS) {
    holdFlag = true;
    holdHandler();   // call the hold interrupt handler
  } else {
    Serial.println("[STATUS] TAP detected – brief wake-up.");
  }

  // Stay awake for a fixed period before returning to sleep
  unsigned long awakeUntil = millis() + AWAKE_DURATION_MS;
  Serial.print("[STATUS] Staying awake for ");
  Serial.print(AWAKE_DURATION_MS / 1000);
  Serial.println(" seconds...");

  while (millis() < awakeUntil) {
    // Perform any awake tasks here (sensor reads, display, etc.)
    delay(100);
  }

  // Loop back to enterSleep()
}
