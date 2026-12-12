#include <Arduino.h>

#define LED_PIN 2
#define BUTTON_PIN 4
#define LOW_DURATION 6
#define HIGH_DURATION 2
#define DUTY_CYCLE HIGH_DURATION / (HIGH_DURATION + LOW_DURATION)

static void non_blocking_delay()
{
	// Get the current time count
	static uint32_t startTime = micros();
	uint32_t currentTime = micros();
	bool pinHigh = false;

	if (((currentTime - startTime) > LOW_DURATION) && (false == pinHigh)) {
		// Set to high
		digitalWrite(LED_PIN, HIGH);
		pinHigh = true;

		// Reset the start time
		startTime = micros();
	} else if (((currentTime - startTime) > HIGH_DURATION) && (true == pinHigh)) {
		// - Set to low
		digitalWrite(LED_PIN, LOW);
		pinHigh = false;

		// Reset the start time
		startTime = micros();
	}
}

void setup()
{
	pinMode(LED_PIN, OUTPUT);
}

void loop()
{
	non_blocking_delay();
}
