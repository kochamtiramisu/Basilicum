#include "pico/stdlib.h"
#include <stdint.h>

typedef struct {
    uint8_t s;
    uint8_t m;
    uint8_t h;
    uint16_t d;
} system_time_t;

typedef struct{
    uint W_1_1;
    uint W_1_2;
    uint W_2_1;
    uint W_2_2;
} motor_pin_connection;


#define numberOfDevices 2
volatile bool pump_1_on_flag[numberOfDevices];
motor_pin_connection M[numberOfDevices];

volatile system_time_t time;

void motor_init(motor_pin_connection *M, uint pin_1_1, uint pin_1_2, uint pin_2_1, uint pin_2_2)
{
    (*M).W_1_1 = pin_1_1;
    (*M).W_1_2 = pin_1_2;
    (*M).W_2_1 = pin_2_1;
    (*M).W_2_2 = pin_2_2;
    gpio_init(pin_1_1);
    gpio_init(pin_2_1);
    gpio_init(pin_1_2);
    gpio_init(pin_2_2);
    gpio_set_dir(pin_1_1, GPIO_OUT);
    gpio_set_dir(pin_1_2, GPIO_OUT);
    gpio_set_dir(pin_2_1, GPIO_OUT);
    gpio_set_dir(pin_2_2, GPIO_OUT);
}

//10ms interval interrupt
bool timer_callback(struct repeating_timer *t){

    //counting miliseconds
    static short int ms = 0;
    ms += 10;
    if(ms>=1000){

        //calculating variables for time structure
        ms -= 1000;
        time.s++;
        if(time.s >= 60){
            time.s -= 60;
            time.m++;
            if(time.m >= 60){
                time.m -= 60;
                time.h++;
                if(time.h >= 24){
                    time.h -= 24;
                    time.d++;
                }
            }
        }
    }
    return true;
}

// Przerwanie co 4 ms - sterowanie silnikiem
bool motor_callback(struct repeating_timer *t) {


    static uint8_t step_state = 0;

    for(int i=0; i<numberOfDevices; i++)
    {
        i=i;
    }


    return true;
}

int main(void) {
    const uint LED_PIN = PICO_DEFAULT_LED_PIN;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    //timer interrupt init
    struct repeating_timer timer;
    add_repeating_timer_ms(10, timer_callback, NULL, &timer);

    struct repeating_timer motor_timer;
    add_repeating_timer_ms(4, motor_callback, NULL, &motor_timer);

    while (1) {
        gpio_put(LED_PIN, time.s%2);
    }
}