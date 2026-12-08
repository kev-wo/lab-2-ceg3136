// Calculator app

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "calc.h"
#include "display.h"
#include "touchpad.h"

#define NMAX 10 // Maximum number of operands 
#define ARITH_ADD 0
#define ARITH_SUB 1
#define ARITH_MUL 2
#define ARITH_DIV 3

static Press_t operation; // Selected operation (digit 1-9)
static Entry_t operand[NMAX]; // Numeric operands
static int count; // Count of operands received

// new
static Entry_t countEntry;
static int arrCount; 
static int showIndex; 

static Entry_t result; // Calculation result


static enum {MENU, PROMPT, ASKCOUNT, ENTRY, RUN, SHOW, SHOWARR, WAIT} state;//modded

// Assembly subroutines to be called as functions
uint32_t Arithmetic(uint32_t sel, uint32_t a, uint32_t b);
uint32_t Gcd(uint32_t a, uint32_t b);
uint32_t Factorial(uint32_t n);
uint32_t Fibonacci(uint32_t n);
void Sort(uint32_t *arr, uint32_t count);
uint32_t Average(uint32_t *arr, uint32_t count);


// Initialization
void Init_Calc (void) {
	DisplayEnable();
	TouchEnable();
}

// Runtime
void Task_Calc (void) {
	switch (state) {
	case MENU:
		// Prepare for a new operation
		operation = NONE;
		for (int i = 0; i < NMAX; i++)
			operand[i] = 0;
		count = 0;
		arrCount = 0;
		countEntry = 0;
		showIndex = 0;
		result = 0;
		// Display menu
		DisplayPrint(CALC, 0, "1+2-3x4/5gcd6!");
		DisplayPrint(CALC, 1, "7fib8srt9avg");
		state = PROMPT;
		break;
	case PROMPT:
		if (operation == NONE)
			operation = TouchInput(CALC);
		switch ((int)operation) {
		case 1: // Add
		case 2: // Subtract
		case 3: // Multiply
		case 4: // Divide
		case 5: // GCD
			// Two-argument operations
			if (count >= 2)
				state = RUN;
			else {
				DisplayPrint(CALC, 0, "Enter #%d:", count + 1);
				state = ENTRY;
			}
			break;
		case 6: // Factorial
		case 7: // Fibonacci
			// One-argument operations
			if (count >= 1)
				state = RUN;
			else {
				DisplayPrint(CALC, 0, "Enter n:");
				state = ENTRY;
			}
			break;
		case 8: // Sort
		case 9: // Average
			// Array operations
			if (arrCount == 0) {
				DisplayPrint(CALC, 0, "How many?(1-10)");
				state = ASKCOUNT;
			}
			else if (count < arrCount) {
				DisplayPrint(CALC, 0, "Enter #%d:", count + 1);
				state = ENTRY;
			}
			else
				state = RUN;
			break;
		default:
			operation = NONE;
			break;
		}
		break;
	case ASKCOUNT: {
		bool doneCount = TouchEntry(CALC, &countEntry);
		DisplayPrint(CALC, 1, "%u", countEntry);
		if (doneCount) {
			arrCount = (int)countEntry;
			if (arrCount < 1) arrCount = 1;
			if (arrCount > NMAX) arrCount = NMAX;
			state = PROMPT;
		}
		break;
	}
	case ENTRY: {
		bool doneEntry = TouchEntry(CALC, &operand[count]);
		DisplayPrint(CALC, 1, "%u", operand[count]);
		if (doneEntry) {
			count++;
			state = PROMPT;
		}
		break;
	}
	case RUN:
		DisplayPrint(CALC, 0, "Calculating...");
		DisplayPrint(CALC, 1, "");
		switch ((int)operation) {
		case 1: result = Arithmetic(ARITH_ADD, operand[0], operand[1]); break;
		case 2: result = Arithmetic(ARITH_SUB, operand[0], operand[1]); break;
		case 3: result = Arithmetic(ARITH_MUL, operand[0], operand[1]); break;
		case 4: result = Arithmetic(ARITH_DIV, operand[0], operand[1]); break;
		case 5: result = Gcd(operand[0], operand[1]); break;
		case 6: result = Factorial(operand[0]); break;
		case 7: result = Fibonacci(operand[0]); break;
		case 8: Sort(operand, (uint32_t)arrCount); showIndex = 0; break;
		case 9: result = Average(operand, (uint32_t)arrCount); break;
		default: break;
		}
		state = (operation == 8) ? SHOWARR : SHOW;
		break;
	case SHOW:
		DisplayPrint(CALC, 0, "Result:");
		if (operation == 9) // show 1 decimal place
			DisplayPrint(CALC, 1, "%u.%u", result / 10, result % 10);
		else
			DisplayPrint(CALC, 1, "%u", result);
		state = WAIT;
		break;
	case SHOWARR:
		// array
		DisplayPrint(CALC, 0, "Sorted #%d:", showIndex + 1);
		DisplayPrint(CALC, 1, "%u", operand[showIndex]);
		if (TouchInput(CALC) != NONE) {
			showIndex++;
			if (showIndex >= arrCount)
				state = WAIT;
		}
		break;
	case WAIT:
		// Press any pad to return to the menu
		if (TouchInput(CALC) != NONE)
			state = MENU;
		break;
	}
}
