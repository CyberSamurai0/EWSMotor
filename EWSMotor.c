#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/pwm.h"

/***** Constant Definitions *****/

// Semantic versioning for build tracking
#define VERSION_MAJOR 0
#define VERSION_MINOR 1
#define VERSION_PATCH 3

#define SERVO_GPIO 15
#define SERVO_MIN_PULSE_US 550
#define SERVO_MAX_PULSE_US 2450
#define SERVO_POS_0_PULSE_US SERVO_MIN_PULSE_US
#define SERVO_POS_90_PULSE_US ((SERVO_MIN_PULSE_US + SERVO_MAX_PULSE_US) / 2)
#define SERVO_POS_180_PULSE_US SERVO_MAX_PULSE_US
#define SERVO_PERIOD_US 20000
#define SERVO_POS_0_DWELL_MS 2000
#define SERVO_POS_90_DWELL_MS 8000
#define SERVO_POS_180_DWELL_MS 2000

// Set to 1 to enable debug mode, which waits for a USB serial connection before proceeding
#define BOOT_DEBUG 0

int main()
{
    // Initialize stdio for USB serial communication
    stdio_init_all();

    // Initialise the Wi-Fi chip
    if (cyw43_arch_init()) {
        printf("Wi-Fi init failed\n");
        return -1;
    }

    #if BOOT_DEBUG
    // Wait for USB serial connection before proceeding
    while (!stdio_usb_connected()) {
        // Check for a connection every tenth of a second
        // Blink the LED every half second
        for (uint8_t i=0; i<10; i++) {
            sleep_ms(100);
            if (stdio_usb_connected()) break;
            if (i == 0) cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
            if (i == 5) cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
        }
    }
    #else
    // Blink LED for four seconds before proceeding
    for (uint8_t i=0; i<4; i++) {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
        sleep_ms(500);
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
        sleep_ms(500);
    }
    #endif

    // Turn on the LED to indicate we're past the boot stage
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);

    // Print version info
    printf("===== Motor System v%d.%d.%d =====\n", VERSION_MAJOR, VERSION_MINOR, VERSION_PATCH);

    gpio_set_function(SERVO_GPIO, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(SERVO_GPIO);
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, 125.0f);
    pwm_config_set_wrap(&config, SERVO_PERIOD_US - 1);
    pwm_init(slice_num, &config, true);
    pwm_set_gpio_level(SERVO_GPIO, SERVO_POS_0_PULSE_US);

    printf("Servo initialized on GPIO %d\n", SERVO_GPIO);

    while (true) {
        printf("Position 1 (0 degrees)\n");
        sleep_ms(SERVO_POS_0_DWELL_MS);
        pwm_set_gpio_level(SERVO_GPIO, SERVO_POS_90_PULSE_US);

        printf("Position 2 (90 degrees)\n");
        sleep_ms(SERVO_POS_90_DWELL_MS);
        pwm_set_gpio_level(SERVO_GPIO, SERVO_POS_180_PULSE_US);

        printf("Position 3 (180 degrees)\n");
        sleep_ms(SERVO_POS_180_DWELL_MS);
        pwm_set_gpio_level(SERVO_GPIO, SERVO_POS_90_PULSE_US);

        printf("Position 2 (90 degrees)\n");
        sleep_ms(SERVO_POS_90_DWELL_MS);
        pwm_set_gpio_level(SERVO_GPIO, SERVO_POS_0_PULSE_US);
    }
}
