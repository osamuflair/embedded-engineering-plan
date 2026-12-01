#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

const byte LED_PIN = 6;

// The FreeRTOS tick on the Uno is 16 ms, so these are multiples of 16
// and are not rounded (480 / 16 = 30 ticks, 960 / 16 = 60 ticks).
const int LED_DELAY_TIME = 480;
const int SERIAL_DELAY_TIME = 960;

// In bytes on AVR. Each task has its own stack, and the Uno has only 2 KB of RAM.
const byte TASK_STACK_SIZE = 128;

// Higher number = higher priority.
const byte LOW_PRIORITY = 0;
const byte HIGH_PRIORITY = 1;

void TaskBlink(void *);
void TaskPrint(void *);

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

  xTaskCreate(
    TaskBlink,
    "Led_Blink",
    TASK_STACK_SIZE,
    NULL,
    HIGH_PRIORITY,
    NULL
  );

  xTaskCreate(
    TaskPrint,
    "Serial_Print",
    TASK_STACK_SIZE,
    NULL,
    LOW_PRIORITY,
    NULL
  );
}

// Empty on purpose: the scheduler runs the tasks.
void loop() {
}

void TaskBlink(void *) {
  for (;;) {
    digitalWrite(LED_PIN, HIGH);
    // vTaskDelay lets other tasks run while this one sleeps. delay() would block them.
    vTaskDelay(LED_DELAY_TIME / portTICK_PERIOD_MS);
    digitalWrite(LED_PIN, LOW);
    vTaskDelay(LED_DELAY_TIME / portTICK_PERIOD_MS);
  }
}

void TaskPrint(void *) {
  for (;;) {
    Serial.println("Hello");
    vTaskDelay(SERIAL_DELAY_TIME / portTICK_PERIOD_MS);
  }
}