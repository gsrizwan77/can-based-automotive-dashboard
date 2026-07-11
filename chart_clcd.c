/*
 * File:   chart_clcd.c
 * Author: rizwan
 *
 * Created on 27 November, 2025, 7:52 PM
 */

#include "clcd.h"
#include <xc.h>

void init_clcd()
{
    TRISD = 0x00;              
    TRISC = TRISC & 0xF8;      
    CLCD_RW = 0;

    __delay_ms(30);

    clcd_write(EIGHT_BIT_MODE, 0);
    __delay_us(4100);
    clcd_write(EIGHT_BIT_MODE, 0);
    __delay_us(100);
    clcd_write(EIGHT_BIT_MODE, 0);
    __delay_us(1);

    CURSOR_HOME;
    __delay_us(100);
    TWO_LINE_5x8_MATRIX_8_BIT;
    __delay_us(100);
    CLEAR_DISP_SCREEN;
    __delay_us(500);
    DISP_ON_AND_CURSOR_OFF;
    __delay_us(100);
}

void clcd_write(unsigned char byte, unsigned char control_bit)
{
    CLCD_RS = control_bit;
    CLCD_RW = 0;
    CLCD_PORT = byte;
    CLCD_EN = 1;
    __delay_us(10);
    CLCD_EN = 0;
    __delay_ms(2);
}

void clcd_goto(unsigned char addr)
{
    clcd_write(addr, 0);
}

void clcd_print(const char *s, unsigned char addr)
{
    clcd_goto(addr);
    while (*s)
        clcd_write(*s++, 1);
}

void clcd_print_num(unsigned int num, unsigned char addr)
{
    char buf[6];
    int i = 0;

    clcd_goto(addr);
    if (num == 0)
    {
        clcd_write('0', 1);
        return;
    }
    while (num > 0 && i < (int)(sizeof(buf) - 1))
    {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    while (i--)
        clcd_write(buf[i], 1);
}
