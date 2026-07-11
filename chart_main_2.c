/*
 * File:   chart_main.c
 * Author: rizwan
 * Created on 27 November, 2025, 7:49 PM
 */

#include <xc.h>                  // PIC18F4580 header file
#include "clcd.h"                // LCD driver header
#include "adc.h"                 // ADC driver header
#include "mkp.h"                 // Matrix keypad header (if used)
#include "digital_keypad.h"      // Digital keypad driver
#include "meassage-handler.h"    // Message handler header
#include "msg_id.h"              // CAN message ID definitions
#include "can.h"                 // CAN driver header
#include "can.h"                 // (Duplicate include - can be removed)

#define _XTAL_FREQ 20000000      // Define crystal frequency for delay functions

// Global variables
unsigned int speed_value = 0;    // Stores ADC-based speed value
unsigned char gear_state = 0;    // Stores current gear position

void init_config(void);          // Function prototype for initialization
void gear_position(void);        // Function prototype for gear handling

// Initialization function
void init_config(void) {

    //init_clcd();               // LCD initialization (currently disabled)
    //init_matrix_keypad();      // Matrix keypad init (currently disabled)

    init_adc();                  // Initialize ADC module
    init_can();                  // Initialize CAN module
    init_digital_keypad();       // Initialize digital keypad
}

// Function to update gear position based on keypad input
void gear_position(void) {

    char key = read_digital_keypad(STATE_CHANGE);  // Read keypad on state change

    if (key == SWITCH1) {         // If increment switch pressed
        if (gear_state < 6) {     // Maximum forward gear = 6
            gear_state++;         // Increase gear
        }
    }

    if (key == SWITCH2) {         // If decrement switch pressed
        if (gear_state > 0) {     // Minimum gear = 0
            gear_state--;         // Decrease gear
        }
    }

    if (key == SWITCH3) {         // If special switch pressed
        gear_state = 7;           // Set gear to 7 (maybe hazard or special mode)
    }
}

// Main function
void main(void) {

    init_config();                // Call initialization function

    while (1) {

        speed_value = read_speed();    // Read speed from ADC

        for (int delay = 300; delay--;);  // Small software delay

        can_transmit(SPEED_MSG_ID, &speed_value, 1);  // Send speed via CAN (1 byte)

        gear_position();          // Update gear based on keypad input

        for (int delay = 400; delay--;);  // Small software delay

        can_transmit(GEAR_MSG_ID, &gear_state, 1);  // Send gear via CAN (1 byte)
    }
}
