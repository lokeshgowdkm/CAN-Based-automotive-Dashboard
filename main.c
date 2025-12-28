/*
 * File:   main.c
 * Author: anil3
 *
 * Created on October 20, 2025, 10:27 PM
 */


#include <xc.h>
#include "clcd.h"
#include "can.h"
#include "msg_id.h"
#include <stdio.h>
char speed[10];
char gear[10];
char rpm[10];
char indicator[10];
uint16_t msg_id;
uint8_t data[8];
uint8_t len;
void main(void) 
{
        
        can_receive(&msg_id, &data, &len);
        if(msg_id == SPEED_MSG_ID)
        {
            //display the speed data in clcd
            clcd_print("SPEED", LINE1(0));
            sprintf(speed, "%d", data[0]);
            clcd_print(speed, LINE2(1));
        }
        else if(msg_id == GEAR_MSG_ID)
        {
            //Display the gear data
            clcd_print("GEAR", LINE1(6)); 
            sprintf(gear,"%c", data[0]);
            clcd_print(gear, LINE2(7));
        }
        else if(msg_id == RPM_MSG_ID )
        {
            clcd_print("RPM", LINE1(11));
            sprintf(rpm, "%d", data[0]);
            clcd_print(rpm, LINE2(11));
        }
        else if(msg_id == INDICATOR_MSG_ID )
        {
            if(data[0] == 1)
            {
                clcd_print("IND", LINE1(15));
                sprintf(indicator, "%d", data[0]);
                clcd_print("<-", LINE2(15));
                PORTB = 0x03;
                for(unsigned int delay = 50000;delay--;);
                PORTB = 0x00;
                for(unsigned int delay = 50000;delay--;);  
                
            }
            else if(data[0] == 2)
            {
                clcd_print("IND", LINE1(15));
                sprintf(indicator, "%d", data[0]);
                clcd_print("OFF", LINE2(15));
                PORTB = 0x00;
            }
            else if(data[0] == 3)
            {
                clcd_print("IND", LINE1(15));
                sprintf(indicator, "%d", data[0]);
                clcd_print("->", LINE2(15));
                PORTB = 0xC0;
                for(unsigned int delay = 50000;delay--;);
                PORTB = 0x00;
                for(unsigned int delay = 50000;delay--;);  
            }
            else if(data[0] == 4)
            {
                clcd_print("IND", LINE1(15));
                sprintf(indicator, "%d", data[0]);
                clcd_print("HZ", LINE2(15));
                PORTB = 0xC3;
                for(unsigned int delay = 50000;delay--;);
                PORTB = 0x00;
                for(unsigned int delay = 50000;delay--;); 
            }
        }
}
