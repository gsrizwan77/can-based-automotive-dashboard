/*
 * File:   ECU_03_main.c
 * Author: rizwan
 * Created on 2 December, 2025, 12:06 PM
 */

#include "can.h"              // CAN driver header
#include "clcd.h"             // LCD driver header
#include "msg_id.h"           // CAN message ID definitions
#include <xc.h>               // PIC18F4580 controller header
#include "meassage-handler.h" // Message handler prototypes

// Function to receive and process CAN data
void process_canbus_data() {

    unsigned int msg_id;   // Variable to store received CAN message ID
    uint8_t data, len;     // Variable to store received data and data length

    can_receive(&msg_id, &data, &len);   // Receive CAN message

    switch (msg_id) {      // Check which message ID is received

        case SPEED_MSG_ID:
            handle_speed_data(&data, len);   // Process speed data
            break;

        case GEAR_MSG_ID:
            handle_gear_data(&data, len);    // Process gear data
            break;

        case RPM_MSG_ID:
            handle_rpm_data(&data, len);     // Process RPM data
            break;

        case INDICATOR_MSG_ID:
            handle_indicator_data(&data, len); // Process indicator data
            break;
    }
}

// Function to handle speed data
void handle_speed_data(uint8_t *data, uint8_t len) {

    unsigned char arr[4];     // Array to store speed as string
    uint8_t speed = *data;    // Extract speed value

    arr[0] = ((speed / 100) % 10) + '0';  // Hundreds digit
    arr[1] = ((speed / 10) % 10) + '0';   // Tens digit
    arr[2] = (speed % 10) + '0';          // Units digit
    arr[3] = '\0';                        // Null terminate string

    clcd_print(arr, LINE2(10));  // Display speed at LCD position
}

// Function to handle RPM data
void handle_rpm_data(uint8_t *data, uint8_t len) {

    unsigned char arr[5];        // Array to store RPM string
    uint16_t rpm_set = (*data) * 60;  // Convert received value to RPM

    arr[0] = (rpm_set / 1000) + '0';        // Thousands digit
    arr[1] = ((rpm_set / 100) % 10) + '0';  // Hundreds digit
    arr[2] = ((rpm_set / 10) % 10) + '0';   // Tens digit
    arr[3] = (rpm_set % 10) + '0';          // Units digit
    arr[4] = '\0';                          // Null terminate string

    clcd_print(arr, LINE2(0));   // Display RPM at LCD position
}

// Function to handle gear data
void handle_gear_data(uint8_t *data, uint8_t len) {

    uint8_t gear = *data;   // Extract gear value

    if (gear == 0) {        // Neutral gear
        clcd_putch(' ', LINE2(14));  // Clear previous character
        clcd_putch('N', LINE2(14));  // Display N
    } 
    else if (gear == 6) {   // Reverse gear
        clcd_putch('R', LINE2(14));  // Display R
    } 
    else {                  // Other gears (1?5)
        clcd_putch(gear + '0', LINE2(14));  // Convert number to ASCII
    }
}

// Function to handle indicator data
void handle_indicator_data(uint8_t *data, uint8_t len) {

    uint8_t ind = data[0];   // Extract indicator value

    switch (ind) {

        case 1:   // Left indicator
            clcd_print("<--", LINE2(5));  // Display left arrow
            RB0 ^= 1;                    // Toggle RB0 LED
            clcd_print(" ", LINE2(8));    // Clear extra space
            break;

        case 2:   // Right indicator
            clcd_print("-->", LINE2(5));  // Display right arrow
            RB7 ^= 1;                    // Toggle RB7 LED
            clcd_print(" ", LINE2(8));    // Clear extra space
            break;

        case 3:   // Hazard indicator
            clcd_print("<-->", LINE2(5)); // Display hazard arrows
            RB0 ^= 1;                    // Toggle left LED
            RB7 ^= 1;                    // Toggle right LED
            break;

        default:  // Indicator OFF
            clcd_print("    ", LINE2(5)); // Clear indicator display
            RB0 = 0;                     // Turn off left LED
            RB7 = 0;                     // Turn off right LED
            break;
    }
}

// Main function
void main(void) {

    TRISB0 = 0;   // Configure RB0 as output (LED)
    TRISB7 = 0;   // Configure RB7 as output (LED)

    init_can();   // Initialize CAN module
    init_clcd();  // Initialize LCD

    while (1) {

        clcd_print("RPM  IND  SPD G ", LINE1(0)); // Display header

        process_canbus_data();  // Continuously process CAN data
    }

    return;
}
