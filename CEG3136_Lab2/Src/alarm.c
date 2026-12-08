/*
 * alarm.c
 *
 *  Created on: Oct 8, 2026
 *      Author: jahme024
 */

#include <stdio.h>
#include "alarm.h"
#include "systick.h"
#include "gpio.h"
#include "display.h"

// GPIO pins

static Pin_t redLED = {GPIOA, 9};
static Pin_t blueLED = {GPIOB, 7};
static Pin_t greenLED = {GPIOC, 7};

static Pin_t sensorModule = {GPIOB, 9};
static Pin_t eSTOP = {GPIOB, 2};
static Pin_t buzzer = {GPIOA, 0};

// ConstantsS

static enum {DISARMED, ARMED, TRIGGERED} state;
# define BLINK_PERIOD 1000 // 1 sec
# define SHORT_PRESS_MAX 2000 // short press under 2 ssec
# define LONG_PRESS_TIME 3000 //long press 3sec
# define PWM_PERIOD 10 // one cycle = 10 ms
# define PWM_DUTY 1    // on for 1 ms of each cycle

// Variables

static volatile int motionDetect = 0;
static volatile int shortPress = 0;
static volatile int longPress = 0;
static volatile int buttonHeld = 0;

static volatile Time_t pressTime;
static Time_t toggleTime;
static int pwmCount = 0; // counts once per millisecond

// Declare interrupt callback functions
static void CallbackMotionDetect();
static void CallbackButtonPress();
static void CallbackButtonRelease();

// Initialization Code
void Init_Alarm (void){
	GPIO_Enable(redLED);
	GPIO_Mode(redLED, OUTPUT);
	GPIO_Output(redLED, LOW);

	GPIO_Enable(blueLED);
	GPIO_Mode(blueLED, OUTPUT);
	GPIO_Output(blueLED, LOW);

	GPIO_Enable(greenLED);
	GPIO_Mode(greenLED, OUTPUT);
	GPIO_Output(greenLED, LOW);

	GPIO_Enable(sensorModule);
	GPIO_Mode(sensorModule, INPUT);
	GPIO_Callback(sensorModule, CallbackMotionDetect, RISE);

	GPIO_Enable(eSTOP);
	GPIO_Mode(eSTOP, INPUT);
	GPIO_Callback(eSTOP, CallbackButtonPress, RISE);
	GPIO_Callback(eSTOP, CallbackButtonRelease, FALL);

	GPIO_Enable(buzzer);
	GPIO_Mode(buzzer, OUTPUT);
	GPIO_Output(buzzer, LOW);

	DisplayEnable();
	DisplayColor(ALARM, WHITE);
	DisplayPrint(ALARM, 0, "DISARMED");

	state = DISARMED; // starts disarmed
	DisplayColor(ALARM, WHITE);
	DisplayPrint(ALARM, 0, "DISARMED");
	printf("DISARMED at time %u because of initialization\n", TimeNow());
}

// Task Code (state machine)
void Task_Alarm (void){

	if (buttonHeld && TimePassedSince(pressTime) >= LONG_PRESS_TIME){
		printf("eSTOP long press detected\n");
		buttonHeld = 0;
		longPress = 1;
	}

	switch (state){

	case DISARMED:
		GPIO_Output(redLED, LOW);
		GPIO_Output(blueLED, LOW);
		GPIO_Output(greenLED, LOW);

		motionDetect = 0;
		longPress = 0;

		if (shortPress){
			shortPress = 0;
			state = ARMED;

			GPIO_Output(blueLED, HIGH); // only works here bc if in armed stage, the timing is messed up cause reset stuff
			GPIO_Output(greenLED, LOW);
			DisplayColor(ALARM, YELLOW);
			DisplayPrint(ALARM, 0, "ARMED");
			printf("ARMED at time %u because of short press\n", TimeNow());
			toggleTime = TimeNow();
		}
		break;

	case ARMED:
		GPIO_Output(redLED, LOW);

		shortPress = 0;

		if (longPress){
			longPress = 0;
			state = DISARMED;
			printf("DISARMED at time %u because of long press\n", TimeNow());
			toggleTime = TimeNow();
			DisplayColor(ALARM, WHITE);
			DisplayPrint(ALARM, 0, "DISARMED");

		}
		else if (motionDetect){
			motionDetect = 0;
			state = TRIGGERED;
			printf("TRIGGERED at time %u because of detected motion\n", TimeNow());
			toggleTime = TimeNow();


		}
		else if (TimePassedSince(toggleTime) >= BLINK_PERIOD){
			GPIO_Toggle(blueLED);
			GPIO_Toggle(greenLED);
			toggleTime = TimeNow();
		}
		break;

	case TRIGGERED:
		GPIO_Output(redLED, HIGH);
		GPIO_Output(blueLED, LOW);
		GPIO_Output(greenLED, LOW);

		pwmCount++;
		if (pwmCount >= PWM_PERIOD) pwmCount = 0;
		if (pwmCount < PWM_DUTY)
    		GPIO_Output(buzzer, HIGH);
		else
    		GPIO_Output(buzzer, LOW);

		motionDetect = 0;

		if (shortPress){
			shortPress = 0;
			state = ARMED;

			GPIO_Output(redLED, LOW);
			GPIO_Output(blueLED, HIGH);
			GPIO_Output(greenLED, LOW);
			GPIO_Output(buzzer, LOW);
			DisplayColor(ALARM, YELLOW);
			DisplayPrint(ALARM, 0, "ARMED");

			printf("ARMED at time %u because of short press\n", TimeNow());
			toggleTime = TimeNow();
		}
		else if (longPress){
			longPress = 0;
			state = DISARMED;
			GPIO_Output(buzzer, LOW);
			printf("DISARMED at time %u because of long press\n", TimeNow());
			toggleTime = TimeNow();
			DisplayColor(ALARM, WHITE);
			DisplayPrint(ALARM, 0, "DISARMED");
		}
		break;

	}
}

void CallbackMotionDetect(void){
	motionDetect = 1;
}
void CallbackButtonPress(void){
	printf("eSTOP press\n");
	pressTime = TimeNow();
	buttonHeld = 1; //the button is down UNTIL release!!
}
void CallbackButtonRelease(void){
	Time_t heldTime = TimePassedSince(pressTime);
	printf("eSTOP release, buttonHeld=%d, held=%u\n", buttonHeld, heldTime);
	if (!buttonHeld) return; // long press already handled/also ignores bounce
	buttonHeld = 0;

	if (heldTime > 20 && heldTime < SHORT_PRESS_MAX){
		shortPress = 1;
	}
}
