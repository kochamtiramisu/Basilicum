#include "pico/stdlib.h"
#include <stdint.h>

#define numberOfDevices 2
#define BUTTON_PIN 22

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


volatile bool pump_on_flag[numberOfDevices];
motor_pin_connection M[numberOfDevices];
volatile bool switchPressedFlag=0;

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

    //counting time:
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


    //button procedure:
    static short unsigned int prevSwState[3]={0, 0, 0};

    bool isSwitchPressed = !gpio_get(BUTTON_PIN);
    if(prevSwState[0] && prevSwState[1] && prevSwState[2] && isSwitchPressed)
        switchPressedFlag = true;
    else
        switchPressedFlag = false;

    prevSwState[2] = prevSwState[1];     //shift register
    prevSwState[1] = prevSwState[0];
    prevSwState[0] = isSwitchPressed;


    //joystick procedure:
    //TODO :D

    return true;
}

// Przerwanie co 4 ms - sterowanie silnikiem
bool motor_callback(struct repeating_timer *t) {


    static uint8_t step_state = 0;
    for(int i=0; i<numberOfDevices; i++)
    {
        if(pump_on_flag[i]){
            switch (step_state){
                case 0:
                gpio_put(M[i].W_1_1, true);
                gpio_put(M[i].W_1_2, false);
                break;

                case 1:
                gpio_put(M[i].W_2_1, true);
                gpio_put(M[i].W_2_2, false);
                break;

                case 2:
                gpio_put(M[i].W_1_2, true);
                gpio_put(M[i].W_1_1, false);
                break;

                case 3:
                gpio_put(M[i].W_2_2, true);
                gpio_put(M[i].W_2_1, false);
                break;
            }
        }
        else{
            gpio_put(M[i].W_1_1, false);
            gpio_put(M[i].W_1_2, false);
            gpio_put(M[i].W_2_1, false);
            gpio_put(M[i].W_2_2, false);
        }
    }
    step_state++;
    if(step_state >= 4) step_state=0;

    return true;
}

int main(void) {

    //GPIO init:
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);  //joystick button as input
    gpio_pull_up(BUTTON_PIN);

    motor_init(&M[0], 2, 3, 4, 5);  //stepper motor 1 pinout
    motor_init(&M[1], 6, 7, 8, 9);  //stepper motor 2 pinout

    //TODO: ADC init for joystick

    //timer interrupts init
    struct repeating_timer timer;
    add_repeating_timer_ms(10, timer_callback, NULL, &timer);

    struct repeating_timer motor_timer;
    add_repeating_timer_ms(4, motor_callback, NULL, &motor_timer);



    //for debug only:   -----------------------------------------------------------------------
    uint led_pin = 25;
    gpio_init(led_pin);
    gpio_set_dir(led_pin, GPIO_OUT);

    // Loop forever
    while (true)
    {
        if(switchPressedFlag)
            gpio_put(led_pin, true);
        else
            gpio_put(led_pin, false);
    }
}