#ifndef HC_SR04_H
#define HC_SR04_H
#include<stdio.h>
typedef void (*hcsr04_write_pin_t)(uint8_t state);//state: 0-low, 1-high
typedef uint8_t (*hcsr04_read_pin_t)(void);//return: 0-low, 1-high
typedef void (*hcsr04_delay_us_t)(uint32_t us);//us: microseconds
typedef uint32_t (*hcsr04_get_us_t)(void);//return: microseconds
typedef struct { 
    hcsr04_write_pin_t write_pin;
    hcsr04_read_pin_t read_pin;
    hcsr04_delay_us_t delay_us;
    hcsr04_get_us_t get_us;
    uint32_t timeout_us;
} hcsr04_t;
void hcsr04_init(hcsr04_t *hcsr04, hcsr04_write_pin_t trigger, hcsr04_read_pin_t echo, 
    hcsr04_delay_us_t delay_us, hcsr04_get_us_t get_us);//timeout_us: timeout in microseconds, default is 30000us
float hcsr04_get_distance_cm(hcsr04_t *hcsr04);// return: distance in cm, -1 means timeout
#endif


