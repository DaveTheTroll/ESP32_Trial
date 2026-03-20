#include <stdio.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip.h"
#include "sdkconfig.h"

static const char *TAG = "Blink 0";
#define BLINK_GPIO 48
static led_strip_handle_t led_strip;

typedef struct RGBColor {
	int r;
	int g;
	int b;
} RGBColor;

RGBColor hsv2rgb(float H, float S, float V) {
    //ESP_LOGI(TAG, "HSV (%.2f, %.2f, %.2f)", H, S, V);
	float r=0, g=0, b=0;
	
	float h = H / 360;
	float s = S / 100;
	float v = V / 100;
	
	int i = floor(h * 6);
	float f = h * 6 - i;
	float p = v * (1 - s);
	float q = v * (1 - f * s);
	float t = v * (1 - (1 - f) * s);
	
	switch (i % 6) {
		case 0: r = v, g = t, b = p; break;
		case 1: r = q, g = v, b = p; break;
		case 2: r = p, g = v, b = t; break;
		case 3: r = p, g = q, b = v; break;
		case 4: r = t, g = p, b = v; break;
		case 5: r = v, g = p, b = q; break;
	}
	
	RGBColor color;
	color.r = r * 16;
	color.g = g * 16;
	color.b = b * 16;
	
	return color;
}

static void blink_led(uint8_t state)
{
	RGBColor rgb = hsv2rgb(state*360.0f/256, 100, 100);
	led_strip_set_pixel(led_strip, 0, rgb.r, rgb.g, rgb.b);
    led_strip_refresh(led_strip);
    //ESP_LOGI(TAG, "LED %d, (%d, %d, %d)", state, rgb.r, rgb.g, rgb.b);
}

static void configure_led()
{
    ESP_LOGI(TAG, "Example configured to blink addressable LED!");
    led_strip_config_t strip_config =
    	{
	        .strip_gpio_num = BLINK_GPIO,
	        .max_leds = 1, // at least one LED on board
    	};
    led_strip_rmt_config_t rmt_config =
    	{
	        .resolution_hz = 10 * 1000 * 1000, // 10MHz
	        .flags.with_dma = false,
	    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    led_strip_clear(led_strip);
}

void app_main(void)
{
	uint8_t state = 0;
    configure_led();

    while (1)
    {
        blink_led(state);
        state += 5;
        vTaskDelay(200 / portTICK_PERIOD_MS);
    }
}
