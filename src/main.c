#include "pico/stdlib.h"
#include <stdint.h>

typedef struct {
    uint8_t s;
    uint8_t m;
    uint8_t h;
    uint16_t d;
} system_time_t;

volatile system_time_t time;

//10ms interval interrupt
bool timer_callback(){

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
}

int main(void) {
    const uint LED_PIN = PICO_DEFAULT_LED_PIN;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    //timer interrupt init
    struct repeating_timer timer;
    add_repeating_timer_ms(10, timer_callback, NULL, &timer);

    while (1) {
        gpio_put(LED_PIN, time.s%2);
    }
}