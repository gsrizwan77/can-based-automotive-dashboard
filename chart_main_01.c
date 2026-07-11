/*
 * File:   chart_main.c
 * Author: rizwan
 *
 * Created on 27 November, 2025, 7:49 PM
 */
#include <xc.h>
#include "clcd.h"
#include "adc.h"
#include "mkp.h"
#include "digital_keypad.h"
#include "meassage-handler.h"
#include "can.h"
#include "msg_id.h"


// Global variables
unsigned int rpm_value = 0;
unsigned char indicator_state = 0;

void init_config(void);
void update_indicators(void);

void init_config(void) {
    init_clcd();
    init_matrix_keypad();
    init_adc();
    init_digital_keypad();
    TRISB0=0;
    TRISB7=0;
}

void update_indicators(void) {
    char key = read_digital_keypad(STATE_CHANGE);

    if (key == SWITCH1) indicator_state = 1;
    else if (key == SWITCH2) indicator_state = 2;
    else if (key == SWITCH3) indicator_state = 3;
    else if (key == SWITCH4) indicator_state = 0;
}

void main(void) {
    init_config();

    while (1) {
        rpm_value = read_rpm();
        can_transmit(RPM_MSG_ID, &rpm_value, 4);
        __delay_us(200);
        update_indicators();
        can_transmit(INDICATOR_MSG_ID, &indicator_state, 1);
        __delay_us(200);


        /*clcd_print("RPM:", 0x80);
        clcd_print_num(rpm_value, 0x85);
        clcd_print("IND:", 0xC0);

        if (indicator_state == 1) clcd_print("<===   ", 0xC4);
        else if (indicator_state == 2) clcd_print("<< >> ", 0xC4);
        else if (indicator_state == 3) clcd_print("===>  ", 0xC4);
        else clcd_print("---    ", 0xC4);*/



        __delay_ms(80);
    }
}
