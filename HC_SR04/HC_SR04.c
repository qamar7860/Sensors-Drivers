#include"stddef.h"
#include"HC_SR04.h"

/***************************************************************************************************************** */

/// @brief Initialize the HC-SR04 sensor
/// @param hcsr04 // @brief Pointer to the hcsr04_t structure 
/// @param trigger // @brief Function pointer to write to the trigger pin
/// @param echo // @brief Function pointer to read from the echo pin
/// @param delay_us // @brief Function pointer to delay for a specified number of microseconds
/// @param get_us // @brief Function pointer to get the current time in microseconds

/******************************************************************************************************************** */
void hcsr04_init(hcsr04_t *hcsr04, hcsr04_write_pin_t trigger, hcsr04_read_pin_t echo, 
    hcsr04_delay_us_t delay_us, hcsr04_get_us_t get_us)
    {
    if(hcsr04==NULL) return;
    hcsr04->write_pin=trigger;
    hcsr04->read_pin=echo;
    hcsr04->delay_us=delay_us;
    hcsr04->get_us=get_us;
    hcsr04->timeout_us=30000;//default timeout is 30000us
}

/*************************************************************************************************************** */

/// @brief Set the timeout for the HC-SR04 sensor
/// @param hcsr04 // @brief Pointer to the hcsr04_t structure
/// @param timeout_us // @brief Timeout in microseconds

/***************************************************************************************************************** */

void hcsr04_set_timeout_us(hcsr04_t *hcsr04, uint32_t timeout_us){
    if(hcsr04==NULL) return;
    hcsr04->timeout_us=timeout_us;
}

/***************************************************************************************************************** */

/// @brief Get the distance measured by the HC-SR04 sensor in centimeters
/// @param hcsr04 // @brief Pointer to the hcsr04_t structure
/// @return Distance in centimeters, or -1 if an error occurred

/***************************************************************************************************************** */

float hcsr04_get_distance_cm(hcsr04_t *hcsr04)
{
    if(hcsr04==NULL) return -1;// Check for NULL pointer
    hcsr04->write_pin(0);// Set the trigger pin low
    hcsr04->delay_us(2);// Wait for 2 microseconds
    hcsr04->write_pin(1);// Set the trigger pin high
    hcsr04->delay_us(10);// Wait for 10 microseconds
    hcsr04->write_pin(0);// Set the trigger pin low

    uint32_t start_time=hcsr04->get_us();// Record the start time
    while(hcsr04->read_pin()==0)// Wait for the echo pin to go high
    {
        if(hcsr04->get_us()-start_time > hcsr04->timeout_us)// Check for timeout
         return -1;
    }
    uint32_t echo_start=hcsr04->get_us();// Record the time when the echo pin goes high
    while(hcsr04->read_pin()==1)// Wait for the echo pin to go low
    {
        if(hcsr04->get_us()-echo_start>hcsr04->timeout_us) // Check for timeout
         return -1;
    }
    uint32_t echo_end=hcsr04->get_us();// Record the time when the echo pin goes low
    uint32_t echo_duration=echo_end-echo_start;// Calculate the duration of the echo pulse
    float distance_cm=(float)echo_duration/58.0f;
    return distance_cm;
}