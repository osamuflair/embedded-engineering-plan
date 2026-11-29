#include <Arduino.h>

const byte LED_PIN = 6;
byte led_state = LOW;
volatile bool second_passed = false;
unsigned long seconds = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

  noInterrupts();         // 1. switch interrupts off while configuring
  TCCR1A = 0;             // 2. clear the control registers
  TCCR1B = 0;
  TCNT1 = 0;              //    and the timer's own counter

  // 3. compare value for a 1-second interrupt:
  //    16 MHz / 1024 prescaler = 15,625 ticks per second
  //    minus 1 because counting starts at 0 -> 15,624
  OCR1A = 15624;

  TCCR1B |= (1 << WGM12);               // 4. CTC mode: restart at 0 on a match
  TIMSK1 |= (1 << OCIE1A);              // 5. enable the compare-match interrupt
  TCCR1B |= (1 << CS12) | (1 << CS10);  // 6. prescaler 1024, the timer starts now
  interrupts();                         // 7. switch interrupts back on
}

void loop() {
  if (second_passed) {
    second_passed = false;
    seconds += 1;
    Serial.print("Seconds: ");
    Serial.println(seconds);
  }
}

// Runs once every second, when the timer reaches OCR1A
ISR(TIMER1_COMPA_vect) {
  digitalWrite(LED_PIN, led_state);
  led_state = !led_state;
  second_passed = true;
}