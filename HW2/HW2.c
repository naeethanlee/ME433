#include "pico/stdlib.h"
#include "hardware/pwm.h"

// Define the pin and the timing constants
#define SERVO_PIN 16
#define PWM_FREQ 50
#define WRAP_VALUE 39062


// Sets the servo angle by calculating the required pulse width.

void set_servo_angle(uint pin, float angle) {
    // Map 0-180 degrees to 0.5ms - 2.5ms pulse widths
    float pulse_width_ms = 0.5f + (angle / 180.0f) * 2.0f;
    
    // Calculate level: (pulse_width / period) * Wrap
    // Period is 20ms for 50Hz
    uint16_t level = (uint16_t)((pulse_width_ms / 20.0f) * (WRAP_VALUE + 1));
    
    pwm_set_gpio_level(pin, level);
}

int main() {
    stdio_init_all();

    // Tell the GPIO it is now controlled by the PWM hardware
    gpio_set_function(SERVO_PIN, GPIO_FUNC_PWM);

    // Find out which PWM slice is connected to our chosen GPIO
    uint slice_num = pwm_gpio_to_slice_num(SERVO_PIN);

    // Set clock divider to 64.0 to bring 125MHz down to a range we can use for 50Hz
    pwm_set_clkdiv(slice_num, 64.0f);
    
    // Set the wrap value (the top of the counter)
    pwm_set_wrap(slice_num, WRAP_VALUE);

    // Enable PWM
    pwm_set_enabled(slice_num, true);

    while (true) {
        // Sweep from 0 to 180
        for (int a = 0; a <= 180; a += 5) {
            set_servo_angle(SERVO_PIN, (float)a);
            sleep_ms(50);
        }
        // Sweep from 180 back to 0
        for (int a = 180; a >= 0; a -= 5) {
            set_servo_angle(SERVO_PIN, (float)a);
            sleep_ms(50);
        }
    }
}