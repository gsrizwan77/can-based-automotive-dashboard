/*
 * File:   min_ECU1.c
 * Author: rizwan
 *
 * Created on 1 December, 2025, 12:45 PM
 */


#include <xc.h>

void main(void) {
    while(1)
    {
         process_canbus_data();
    }
}
