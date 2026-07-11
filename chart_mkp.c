/*
 * File:   chart_mkp.c
 * Author: rizwan
 *
 * Created on 27 November, 2025, 7:58 PM
 */


#include <xc.h>
#include "mkp.h"
#include "clcd.h"
#include "adc.h"
extern unsigned char gear_state;

void init_matrix_keypad(void)
{
    TRISB = 0x1E;
    RBPU = 0;
}

unsigned char scan_key(void)
{
    R0 = 0; R1 = 1; R2 = 1;
    if(C0 == 0) return '1';
    if(C1 == 0) return '4';
    if(C2 == 0) return 7;
    if(C3 == 0) return 10;

    R0 = 1; R1 = 0; R2 = 1;
    if(C0 == 0) return '2';
    if(C1 == 0) return 5;
    if(C2 == 0) return 8;
    if(C3 == 0) return 11;

    R2 = 0; R1 = 1; R0 = 1;
    if(C0 == 0) return '3';
    if(C1 == 0) return 6;
    if(C2 == 0) return 9;
    if(C3 == 0) return 12;

    return 0;
}

unsigned char read_matrix_keypad(unsigned char detection_type)
{
    static unsigned char once = 1;
    if(detection_type == LEVEL)
        return scan_key();
    else if(detection_type == STATE_CHANGE)
    {
        unsigned char key = scan_key();
        if((key != ALL_RELEASED) && once)
        {
            once = 0;
            return key;
        }
        else if(key == ALL_RELEASED)
        {
            once = 1;
        }
        return ALL_RELEASED;
    }
}
