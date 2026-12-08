// Main program

#include <stdio.h>
#include "display.h"
#include "touchpad.h"
#include "calc.h"


// Header files for drivers
#include "systick.h"
#include "i2c.h"

// Header files for apps
#include "alarm.h"

int main(void)
{
    ConfigureSysClk();

    printf("Welcome to %c%c%c%c!\n", 69, 71, 0xC0);

    // Initialize apps
    Init_Alarm();
    Init_Calc();

    StartSysTick();

    while (1) {
        // Run apps
        Task_Alarm();
        Task_Calc();//had to fix a bunch of this stuff despite it not being in lab manual

        //Hauskeeping
        UpdateDisplay();
        ScanTouchpad();
        ServiceI2CRequests();

        WaitForSysTick();
    }
}
