/*
 * File:   chart_adc.c
 * Author: rizwan
 *
 * Created on 27 November, 2025, 7:54 PM
 */


#include <xc.h>
#include"adc.h"
#include "clcd.h"
extern unsigned int rpm_value;

#define CHANNEL4 0x04

void init_adc(void)
{
    ADFM = 1;
    ACQT2 = 0; ACQT1 = 1; ACQT0 = 0;
    ADCS0 = 0; ADCS1 = 1; ADCS2 = 0;
    GODONE = 0;
    VCFG1 = 0; VCFG0 = 0;
    ADRESH = 0; ADRESL = 0;
    ADON = 1;
}

unsigned short read_adc(unsigned char channel)
{
    unsigned short reg_val;
    ADCON0 = (ADCON0 & 0xC3) | (channel << 2);
    GO = 1;
    while(GO);
    reg_val = (ADRESH << 8) | ADRESL;
    return reg_val;
}

unsigned int read_speed(void)
{
    unsigned int adc_val = read_adc(CHANNEL4);
    return (adc_val/10.23);
}
