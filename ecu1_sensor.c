#include "ecu1_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "clcd.h"
#include <stdio.h>
#include "matrix_keypad.h"
#define _XTAL_FREQ 20000000
char arr[] = {'N','1','2','3','4','5','R','C'};
static char key;
static int i = 0;

uint16_t get_speed()
{
    // Implement the speed function
    unsigned short adc_value = read_adc(CHANNEL4);
    unsigned long int speed = adc_value * (100.0/1024.0);
    return speed;
}

unsigned char get_gear_pos()
{
    // Implement the gear function
    
    key = read_switches(1);
//     _delay(300);
    if(key == 0)
    {
        if(i <= 5)
        {
            i++;
        }
    }
    else if(key == 1)
    {
        if(i >= -1)
        {
            i--;
        }
    }
    else if(key == 2)
    {
        return arr[7];
    }
    
    if(i >= 0 || i <= 6)
    {
        return arr[i];
    }
    
    
}