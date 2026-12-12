#include <esp32-hal-adc.h>
#include <esp32-hal.h>
#include <Arduino.h>
#include <freertos/idf_additions.h>

constexpr uint32_t ANALOG_PIN		= 2;
constexpr uint32_t BAUD_RATE		= 9'600;
constexpr uint32_t STACK_SIZE		= 4'096;
constexpr uint32_t ANALOG_THRESHOLD = 2'048;

SemaphoreHandle_t g_lock = xSemaphoreCreateMutex();

TaskHandle_t g_measure_task_handle;
TaskHandle_t g_report_task_handle;

/// Global count of the number of times our analog threshold was crossed.
volatile uint32_t g_threshold_crossed_count = 0;

/// Global time since the threshold began to be crossed.
volatile uint32_t g_total_threshold_time_ms = 0;

void create_tasks();
void measure_task(void* parameters);
void report_task(void* parameters);

// The "measure" task must check for an analog input input,
// and if the analog input is greater than or equal to 2048,
// increment a global "threshold crossed" counter.
// Next, as long as the threshold is crossed,
// add the amount of time spent over the threshold in milliseconds to a global
// "total time over threshold" counter and finally yield for 1 tick (i.e. vTaskDelay(1)).
// If the analog input is less than 2048, call vTaskDelay to allow other tasks to run.
void measure_task(void* parameters)
{
	while (true)
	{
		// Check if the threshold has been exceeded
		if (analogRead(ANALOG_PIN) >= ANALOG_THRESHOLD)
		{
			xSemaphoreTake(g_lock, portMAX_DELAY);
			{ // Critical region begin
				// Increment count
				g_threshold_crossed_count += 1;
			} // Critical region end
			xSemaphoreGive(g_lock);

			// Check if the read analogic value exceeds out max value
			while (analogRead(ANALOG_PIN) >= ANALOG_THRESHOLD)
			{
				static uint32_t start_time_ms = millis(); // Relative start time
				uint32_t current_time_ms = millis();

				xSemaphoreTake(g_lock, portMAX_DELAY);
				{ // Critical region begin
					// Update duration
					g_total_threshold_time_ms += current_time_ms - start_time_ms;
				} // Critical region end
				xSemaphoreGive(g_lock);

				// Update the relative start time for next period
				if (start_time_ms != current_time_ms)
				{
					// Ensure it doesn't keep equaling 0
					start_time_ms = current_time_ms;
				}

				// Yield
				vTaskDelay(1);
			}
		}

		// Yield
		vTaskDelay(1);
	}
}

// The "report" task must read the global threshold crossings and global total time over
// threshold counters and print them to the serial monitor at 1Hz.
//
// Regardless if the threshold is crossed or not, the "report" task should report the latest
// updates. For example, if the analog input is beyond the threshold for the past 5 seconds, the
// "report" task should show a gradually increasing total time crossed counter.
void report_task(void* parameters)
{
	// Loop at 1Hz
	while (true)
	{
		// Local variables for copying the global variables
		uint32_t threshold_crossed_count;
		uint32_t total_threshold_time_ms;

		xSemaphoreTake(g_lock, portMAX_DELAY);
		{ // Critical region begin
			// Copy global vars to local vars
			threshold_crossed_count = g_threshold_crossed_count;
			total_threshold_time_ms = g_total_threshold_time_ms;
		} // Critical region end
		xSemaphoreGive(g_lock);

		// Display the measured values
		Serial.printf(
			"Threshold crossings count: %u, Threshold crossed duration (ms): %u\n",
			threshold_crossed_count,
			total_threshold_time_ms);

		// Delay for second
		vTaskDelay(pdMS_TO_TICKS(1'000));
	}
}

/// Create the RTOS tasks for the ``measure_task`` and ``report_task``.
void create_tasks()
{
	xTaskCreate(measure_task, "measure_task", STACK_SIZE, nullptr, 1, &g_measure_task_handle);

	xTaskCreate(report_task, "report_task", STACK_SIZE, nullptr, 1, &g_report_task_handle);
}

void setup()
{
	// Begin our serial connection
	Serial.begin(BAUD_RATE);

	// Create the RTOS tasks
	create_tasks();
}

void loop()
{
	// Delete Arduino loop task
	vTaskDelete(nullptr);
}
