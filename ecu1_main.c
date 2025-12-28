#include "adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"
#include "uart.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include <stdio.h>
char speed[10];
static char gear[5];
void init_config(void)
{
    
    
    //LED configuration
    TRISB = 0x00;
    PORTB = 0x00;

    // SSD configuration
    TRISD = 0x00;
    TRISA = TRISA & 0xF0;
    PORTA = PORTA & 0xF0;

}
uint16_t msg_id;
uint8_t data[8];
uint8_t len;
int main()
{
    //Call the functions
    init_config();
    init_adc();
    init_can();
    init_clcd();
//    init_digital_keypad();
    init_matrix_keypad();
    init_uart();
    while(1)
    {
        // transmitte speed value to the CAN
        uint8_t speed_val = get_speed();
        unsigned char gear_pos = get_gear_pos();
        can_transmit(SPEED_MSG_ID, &speed_val, 3);
        can_receive(&msg_id, &data, &len);
        if(msg_id == SPEED_MSG_ID)
        {
            //display the speed data in clcd
            clcd_print("SPEED", LINE1(0));
            sprintf(speed, "%d", data[0]);
            clcd_print(speed, LINE2(1));
        } 
        // transmitte gear value to the CAN
        can_transmit(GEAR_MSG_ID, &gear_pos, 1);
        //CAN receive 
        can_receive(&msg_id, &data, &len);
        if(msg_id == GEAR_MSG_ID)
        {
            //Display the gear data
            clcd_print("GEAR", LINE1(11)); 
            sprintf(gear,"%c", data[0]);
            clcd_print(gear, LINE2(12));
        }
        
    }

}