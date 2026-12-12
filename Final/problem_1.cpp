// Write an Arduino Uno program using the Arduino libraries to do the following:

// Read two integers from the serial monitor for frequency and duty cycle,
// then set a PWM output pin on the Arduino Uno using this frequency and duty cycle.

// You must implement limits of
// (100 to 10000) and (0 to 100) for the frequency and duty cycle, respectively.


#include <Arduino.h>

constexpr uint32_t ARDUINO_CLOCK = 1000000;

/// Baud rate to use for Serial comms
constexpr uint16_t BAUD_RATE = 9600;

/// OC1A, the Timer1 output pin
constexpr uint8_t PWM_PIN = 9;

/// Max frequency value
constexpr int32_t FREQ_MAX = 10000;
/// Min frequency value
constexpr int32_t FREQ_MIN = 100;

/// Max duty value
constexpr int32_t DUTY_MAX = 100;
/// Min duty value
constexpr int32_t DUTY_MIN = 0;

/// The complete duty cycle value
constexpr uint8_t DUTY_CYCLE = (1 << 8) - 1;

uint8_t g_duty	= DUTY_CYCLE / 2;
uint16_t g_freq = FREQ_MAX / 2;

/// Return the clamped value between the min and max
template <typename T>
T clamp(T val, T min, T max)
{
    // Check min bound
	if (val < min)
	{
		return min;
	}

    // Check max bound
	if (val > max)
	{
		return max;
	}

	return val;
}

void setup()
{
    // Start serial connection
	Serial.begin(BAUD_RATE);

    // No PWM settings were specified, so borrowed project 4 impl.
	// Setup Timer1 for PWM: phase correct, prescaler 8.
	// The timer counts 0 -> ICR1 -> 0 at 2 MHz, so one period is ICR1 microseconds.
	TCCR1A = _BV(COM1A1) | _BV(WGM11);					// PWM output on OC1A
	TCCR1B = _BV(WGM13) | _BV(CS11);					// top = ICR1, prescaler 8
	ICR1   = ARDUINO_CLOCK / g_freq;					// period (us)
	OCR1A  = g_duty * ICR1 / DUTY_CYCLE; // high time (us)

	// Configure PWM pin to output
	pinMode(PWM_PIN, OUTPUT);
}

void loop()
{
	// Check for available data
	if (1 == Serial.available())
	{
		// Read entered command
		String input = Serial.readStringUntil('\n');

		// Extract the command
		char cmd	= input[0];

        // Extract the inputted integer (assumes a valid integer)
		int32_t val = input.substring(1).toInt();

		// Update the frequency
		if (cmd == 'f')
		{
            // Clamp the freq to a valid range
			int32_t clamped_val = clamp(val, FREQ_MIN, FREQ_MAX);
			g_freq				= clamped_val;
		}
		// Update the duty
		else if (cmd == 'd')
		{
            // Clamp the duty to a valid range
			int32_t clamped_val = clamp(val, DUTY_MIN, DUTY_MAX);
			g_duty				= clamped_val;
		}

		// Write the updated duty and frequency values
        // Update both the duty and freq on a change for simplicity
		ICR1  = ARDUINO_CLOCK / g_freq;		// period (us)
		OCR1A = g_duty * ICR1 / DUTY_CYCLE; // Keep previous duty cycle
	}
}
