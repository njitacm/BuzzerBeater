/**
  *
  * 
  * @file main.h
  * @author Matthew Adam Padilla
  * @date 02-October-2025
  * 
  *
  */

#ifndef MAIN_H
#define MAIN_H
#define _COSMIC_

// Includes
#include "mods0.h"
#include "include/spl/stm8s.h"
#include "include/spl/stm8s_gpio.h"
#include "include/spl/stm8s_exti.h"
#include "include/spl/stm8s_itc.h"
#include <iostm8.h>


//#define Intr @interrupt
//typedef CON void interrupt;

/*!< Interrupt Service Routine(ISR) function type */
typedef @interrupt void   interrupt;

// PORT D
#define BUZZER_1 GPIO_PIN_2
#define CYCLE_INCR GPIO_PIN_6

// PORT C
#define BUZZER_2 GPIO_PIN_7
#define LED_1 GPIO_PIN_3
#define LED_2 GPIO_PIN_4
#define LED_3 GPIO_PIN_5
#define LED_4 GPIO_PIN_6

// PORT B
#define BUZZER_3 GPIO_PIN_5

// PORT A
#define BUZZER_4 GPIO_PIN_1

    // Global Variables
    volatile uint8_t current = 0x00;
volatile uint8_t order[4] = {0x00, 0x00, 0x00, 0x00};

// Function Signatures
void delay(void);

void delaywith(uint32_t);

void increment_cycle(void);

interrupt buzzer_pressedD(void);

interrupt buzzer_pressedC(void);

interrupt buzzer_pressedB(void);

interrupt buzzer_pressedA(void);

#endif

