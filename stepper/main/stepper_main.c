#include <stdio.h>
#include "freertos/FreeRTOS.h"

#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip.h"
#include "sdkconfig.h"
#include "StepperMotor.h"

static const char *TAG = "stepper";
#define BLINK_GPIO 48

static uint8_t s_led_state = 0;

static led_strip_handle_t led_strip;

static void blink_led(void)
{
    // If the addressable LED is enabled
    if (s_led_state) {
        /* Set the LED pixel using RGB from 0 (0%) to 255 (100%) for each color */
        led_strip_set_pixel(led_strip, 0, 10, 0, 0);
        /* Refresh the strip to send data */
        led_strip_refresh(led_strip);
    } else {
        /* Set all LED off to clear all pixels */
        led_strip_clear(led_strip);
    }
}

static void configure_led(void)
{
    //ESP_LOGI(TAG, "Configured to addressable LED!");
    led_strip_config_t strip_config = {
        .strip_gpio_num = BLINK_GPIO,
        .max_leds = 1 // at least one LED on board
    };
    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000, // 10MHz
        .flags.with_dma = false
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    led_strip_clear(led_strip);
}

void app_main(void)
{
    configure_led();
    StepperMotor stepper = {{18,17,16,15}, 10, 0};
    stepperSetup(&stepper);

	ESP_LOGI(TAG, "STEPPER DELAY %dms", stepper.duration);

	//int i = 0;
    while (1) {
        //if ((i++%20) == 0)
        {
        	//ESP_LOGI(TAG, "Turning the LED %s!", s_led_state == true ? "ON" : "OFF");
	        blink_led();
	        s_led_state = !s_led_state;
        }
        stepperStep(&stepper, 128);
    }
}
