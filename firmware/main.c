/* ========================================
 * Vehicle overload indicator firmware: HX711 load-cell readout and max-load warning (PSoC).
 *
 * Copyright (c) 2026 Michael Cockerham
 * SPDX-License-Identifier: MIT
 * ========================================
*/

////// just read raw values ////////////////////////////////////
/*
#include "project.h"

// Define macros to match your pin names from TopDesign
#define HX711_SCK_Write(x)     HX711_SCK_Write(x)
#define HX711_DOUT_Read()      HX711_DOUT_Read()

char buffer[64];

// HX711 read function (24-bit, signed)
long HX711_ReadRaw(void)
{
    long count = 0;
    uint8_t i;

    // Wait for HX711 to become ready (DOUT = LOW)
    while (HX711_DOUT_Read())
    {
        CyDelay(1);
    }

    for (i = 0; i < 24; i++)
    {
        HX711_SCK_Write(1);
        CyDelayUs(1);
        count = count << 1;
        HX711_SCK_Write(0);
        CyDelayUs(1);

        if (HX711_DOUT_Read())
        {
            count++;
        }
    }

    // Send 25th clock pulse (set gain to 128)
    HX711_SCK_Write(1);
    CyDelayUs(1);
    HX711_SCK_Write(0);
    CyDelayUs(1);

    // Convert 24-bit to 32-bit signed value
    if (count & 0x800000)
    {
        count |= 0xFF000000;
    }

    return count;
}

int main(void)
{
    CyGlobalIntEnable;

    UART_Start();
    HX711_SCK_Write(0); // Make sure SCK is low to start

    UART_PutString("HX711 Raw Read Test\r\n");

    while (1)
    {
        long raw = HX711_ReadRaw();

        sprintf(buffer, "Raw: %ld\r\n", raw);
        UART_PutString(buffer);

        CyDelay(500);
    }
}


*/

/*
////////////////////// calibration test (last test = 10154) /////////////////////////
#include "project.h"
#include <stdio.h>

// Define macros for pin access
#define HX711_SCK_Write(x)     HX711_SCK_Write(x)
#define HX711_DOUT_Read()      HX711_DOUT_Read()

// Reads 24-bit value from HX711
long HX711_ReadRaw(void)
{
    long count = 0;
    uint8_t i;

    while (HX711_DOUT_Read())
    {
        CyDelay(1);
    }

    for (i = 0; i < 24; i++)
    {
        HX711_SCK_Write(1);
        CyDelayUs(1);
        count = count << 1;
        HX711_SCK_Write(0);
        CyDelayUs(1);

        if (HX711_DOUT_Read())
        {
            count++;
        }
    }

    HX711_SCK_Write(1);
    CyDelayUs(1);
    HX711_SCK_Write(0);
    CyDelayUs(1);

    if (count & 0x800000)
    {
        count |= 0xFF000000;
    }

    return count;
}

int main(void)
{
    CyGlobalIntEnable;

    UART_Start();
    HX711_SCK_Write(0);

    UART_PutString("HX711 Calibration (lbs)\r\n");

    long zeroValue = 0;
    long knownWeightValue = 0;
    float knownWeightLbs = 15.0;  // Change this to your known weight in pounds

    char buffer[64];

    // Step 1: Tare (no weight)
    UART_PutString("Remove all weight from scale. Taring...\r\n");
    CyDelay(3000);
    zeroValue = HX711_ReadRaw();
    sprintf(buffer, "Tare complete. Zero raw: %ld\r\n", zeroValue);
    UART_PutString(buffer);

    // Step 2: Ask user to place weight
    sprintf(buffer, "Place a known weight of %.2f lbs on the scale.\r\n", knownWeightLbs);
    UART_PutString(buffer);
    UART_PutString("Waiting 5 seconds...\r\n");
    CyDelay(5000);

    knownWeightValue = HX711_ReadRaw();
    sprintf(buffer, "Raw with known weight: %ld\r\n", knownWeightValue);
    UART_PutString(buffer);

    // Step 3: Calculate calibration factor
    long difference = knownWeightValue - zeroValue;
    float calibrationFactor = difference / knownWeightLbs;

    // Print calibration factor without using %f
    int calInt = (int)calibrationFactor;
    int calFrac = (int)((calibrationFactor - calInt) * 100);
    if (calFrac < 0) calFrac *= -1;

    sprintf(buffer, "Calibration Factor: %d.%02d\r\n", calInt, calFrac);
    UART_PutString(buffer);

    UART_PutString("Use this value as CALIBRATION_FACTOR in your code.\r\n");

    while (1); // Stop here
}

*/



///////////////  MAIN CODE FOR PROJECT    ////////////////////////


#include "project.h"
#include <stdio.h>

// Define macros for pin access
#define HX711_SCK_Write(x)     HX711_SCK_Write(x)
#define HX711_DOUT_Read()      HX711_DOUT_Read()
#define MAX_WEIGHT_LBS 30                            // Set your max limit here
// Calibration constant 
#define CALIBRATION_FACTOR     10154

long zeroOffset = 0;
// Read 24-bit raw value from HX711
long HX711_ReadRaw(void)
{
    long count = 0;
    uint8_t i;

    // Wait for the HX711 to become ready (DT LOW)
    while (HX711_DOUT_Read())
    {
        CyDelay(1); // Small delay to avoid locking CPU
    }
    // Pulse the HX711
    for (i = 0; i < 24; i++)  
    {
        HX711_SCK_Write(1);
        CyDelayUs(1);
        count = count << 1;
        HX711_SCK_Write(0);
        CyDelayUs(1);

        if (HX711_DOUT_Read())
        {
            count++;
        }
    }

    // 25th pulse to set gain (128)
    HX711_SCK_Write(1);
    CyDelayUs(1);
    HX711_SCK_Write(0);
    CyDelayUs(1);

    // Sign extend if negative (24-bit two's complement)
    if (count & 0x800000)
    {
        count |= 0xFF000000;
    }

    return count;
}

// Convert raw value to pounds
float ConvertToLbs(long raw)
{
    return ((float)(-raw)) / CALIBRATION_FACTOR;
}
  ///////////////////////////////////////////////////////
// LED update 
void UpdateLEDs(float weightLbs)
{
    if (weightLbs < (MAX_WEIGHT_LBS / 2.0)) {
        LED_Green_Write(1);
        LED_Yellow_Write(0);
        LED_Red_Write(0);
    }
    else if (weightLbs < MAX_WEIGHT_LBS) {
        LED_Green_Write(0);
        LED_Yellow_Write(1);
        LED_Red_Write(0);
    }
    else {
        LED_Green_Write(0);
        LED_Yellow_Write(0);
        LED_Red_Write(1);
    }
}
///////////////////////////////////////////////////////////


// Main program and loops
int main(void)
{
    CyGlobalIntEnable;

    UART_Start(); // Start UART for output
    HX711_SCK_Write(0); // Ensure SCK is low at startup

    UART_PutString("HX711 Initialized\r\n");

    long rawValue;
    float weightLbs;
    char buffer[64];

    // Tare: read zero value at startup
    UART_PutString("Taring scale...\r\n");
    CyDelay(2000); // Let things settle
    zeroOffset = HX711_ReadRaw();
    sprintf(buffer, "Tare value: %ld\r\n", zeroOffset);
    UART_PutString(buffer);

    while (1)
    {
        rawValue = HX711_ReadRaw();
        long netValue = zeroOffset - rawValue;  // <-- subtract tare value
        weightLbs = ConvertToLbs(netValue);     // Use delta
        
        // Update LEDs based on weight
        UpdateLEDs(weightLbs);

        int weightInt = (int)weightLbs;
        int weightFrac = (int)((weightLbs - weightInt) * 100);
        if (weightFrac > 0) weightFrac += 1;

        sprintf(buffer, "Raw: %ld\tNet: %ld\tWeight: %d.%02d lbs\r\n",
                rawValue, netValue, weightInt, weightFrac);
        UART_PutString(buffer);

        CyDelay(500);
    }
}


////////////////////puls and dt trans test ///////////////////////////////////
/*
#include "project.h"
#include <stdio.h>



int main(void)
{
     CyGlobalIntEnable;
    UART_Start();
    UART_PutString("HX711 Initialized\r\n");
       
    for (int i = 0; i < 10; i++) {
    HX711_SCK_Write(1); CyDelay(1);
    HX711_SCK_Write(0); CyDelay(1);
    UART_PutString("SCK Pulse\r\n");
}
    
    while (1)
    {
        if (!HX711_DOUT_Read())
        {
            UART_PutString("DT is LOW  data ready\r\n");
        }
        else
        {
            UART_PutString("DT is HIGH  waiting\r\n");
        }

        CyDelay(1000);
    }
}
    
*/