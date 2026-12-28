/**
 * 28BYJ-48 stepper motor control for RP2040 (Pico SDK, pure C)
 * Requires a ULN2003 driver board.
 *
 * Wiring:
 *   GPIO 6 -> ULN2003 IN1
 *   GPIO 7 -> ULN2003 IN2
 *   GPIO 8 -> ULN2003 IN3
 *   GPIO 9 -> ULN2003 IN4
 *   ULN2003 VCC (logic) -> 3.3V
 *   ULN2003 motor VCC    -> Pico VBUS (5V)  [red motor wire]
 *   GND common to both
 *
 * Half-step sequence: A-AB-B-BC-C-CD-D-DA  (8 steps)
 * 4096 half-steps per output-shaft revolution (64:1 gearbox).
 */

#include "pico/stdlib.h"
#include "hardware/gpio.h"

#define MOTOR_IN1 6
#define MOTOR_IN2 7
#define MOTOR_IN3 8
#define MOTOR_IN4 9

// Half-step sequence (8 steps). 1 = coil energised, 0 = off.
static const uint8_t step_sequence[8][4] = {
    {1, 0, 0, 0}, // A
    {1, 1, 0, 0}, // AB
    {0, 1, 0, 0}, // B
    {0, 1, 1, 0}, // BC
    {0, 0, 1, 0}, // C
    {0, 0, 1, 1}, // CD
    {0, 0, 0, 1}, // D
    {1, 0, 0, 1}  // DA
};

static const uint motor_pins[4] = {MOTOR_IN1, MOTOR_IN2, MOTOR_IN3, MOTOR_IN4};
static int current_step = 0;

void motor_init(void) {
    for (int i = 0; i < 4; i++) {
        gpio_init(motor_pins[i]);
        gpio_set_dir(motor_pins[i], GPIO_OUT);
        gpio_put(motor_pins[i], 0);
    }
}

static void apply_step(void) {
    for (int i = 0; i < 4; i++) {
        gpio_put(motor_pins[i], step_sequence[current_step][i]);
    }
}

void motor_step_forward(void) {
    current_step = (current_step + 1) % 8;
    apply_step();
}

void motor_step_backward(void) {
    current_step = (current_step + 7) % 8; // +7 = -1 mod 8
    apply_step();
}

/**
 * Move the motor by a number of half-steps.
 * Positive = forward, negative = backward.
 * delay_us controls speed. 1000–2000 µs is a good starting range
 * for the 28BYJ-48 in half-step mode[reference:8].
 */
void motor_move_steps(int steps, uint32_t delay_us) {
    int dir = (steps >= 0) ? 1 : -1;
    int count = (steps >= 0) ? steps : -steps;

    for (int i = 0; i < count; i++) {
        if (dir > 0) motor_step_forward();
        else         motor_step_backward();
        sleep_us(delay_us);
    }
    // De-energise coils when idle to reduce heating.
    for (int i = 0; i < 4; i++) gpio_put(motor_pins[i], 0);
}

int main() {
    stdio_init_all();
    motor_init();

    while (1) {
        // One full output revolution = 4096 half-steps.
        // At 2 ms per step this takes ~8 seconds.
        motor_move_steps(4096, 2000);

        sleep_ms(1000);

        // Reverse one full revolution.
        motor_move_steps(-4096, 2000);

        sleep_ms(1000);
    }

    return 0;
}
