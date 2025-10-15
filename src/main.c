/**
  *
  *
  * @file main.c
  * @author Matthew Adam Padilla
  * @date 02-October-2025
  *
  * @brief
  * Utilizing External interrupts to determine which BUZZER was pressed first.
  * Press order will be saved in an array.
  * The press order can be cycled through manually using the Cycle Increment button
  * There will be an LED associated to each Buzzer respectively
  * When cycling through the order with the Cycle Increment button the LED corresponding to the current order will turn on
  * There will also be an easy access reset button to reset the MCU
  * 
  * BUZZER 1: Pin D2
  * BUZZER 2: Pin C7
  * BUZZER 3: Pin B5
  * BUZZER 4: Pin A1
  *
  * LED 1: Pin C3
  * LED 2: Pin C4
  * LED 3: Pin C5
  * LED 4: Pin C6
  * 
  * CYCLE_INCREMENT: Pin D6 
  *
  * 
  */

// Includes
#include "include/main.h"


/**
  *
  * @brief Delay by 500000 loop iterations
  * 
  * @retval None
  * 
  */
void delay(void)
{
	uint32_t i;
	for (i = 500000; i > 0; i--);
}

/**
  *
  * @brief Delay by given number of loop iterations
  * 
  * @param start # of loops
  * 
  * @retval None
  * 
  */
void delaywith(uint32_t start)
{
	uint32_t i;
	for (i = start; i > 0; i--);
}

/**
  * 
  * @brief Cycles through array of LED GPIO registers in order writing to their output data register
  *
  * @param None
  *
  * @retval None
  *
  */
void increment_cycle(void)
{
	// Number that cycles through the order array
	uint8_t index = 0x00;

	// Used so that index only changes for rising-edge triggers of the cycle button
	uint8_t high_level_prev = 0x00;

	delaywith((uint32_t)40000);

	// The first LED associated with a buzzer blinks

	while (1)
	{

		// Reset cycle
		if (order[index] == 0x00)
		{
			index = 0x00;
			GPIO_Write(GPIOC, order[index]);
		}

		// First LED flashes the rest stay on
		if (index == 0x00)
		{
			GPIO_WriteReverse(GPIOC, order[index]);
			delaywith((uint32_t)20000);
		}
		else
			GPIO_Write(GPIOC, order[index]);

		// Increments only on rising-edge signal from button
		index += (uint8_t)(!high_level_prev && ((GPIOD->IDR & (uint8_t)CYCLE_INCR) != 0x00));
		high_level_prev = (uint8_t)((GPIOD->IDR & (uint8_t)CYCLE_INCR) != 0x00);
	}
}

/**
  * 
  * @brief ISR associated with Interrupt for GPIOD line. Correlated with orange buzzer.
  *
  * @param None
  * 
  * @retval None
  *
  */
interrupt buzzer_pressedD(void) 
{
	// Add to cycle order if this button has not already been pressed
	if(order[0] != LED_1 && order[1] != LED_1 && order[2] != LED_1 && order[3] != LED_1)
		order[current++] = (uint8_t)LED_1;
}

/**
  * 
  * @brief ISR associated with Interrupt for GPIOC line. Correlated with green buzzer.
  *
  * @param None
  * 
  * @retval None
  *
  */
interrupt buzzer_pressedC(void)
{
	// Add to cycle order if this button has not already been pressed
	if (order[0] != LED_2 && order[1] != LED_2 && order[2] != LED_2 && order[3] != LED_2)
		order[current++] = (uint8_t)LED_2;
}

/**
  * 
  * @brief ISR associated with Interrupt for GPIOB line. Correlated with blue buzzer.
  *
  * @param None
  *
  * @retval None
  *
  */
interrupt buzzer_pressedB(void)
{
	// Add to cycle order if this button has not already been pressed
	if (order[0] != LED_3 && order[1] != LED_3 && order[2] != LED_3 && order[3] != LED_3)
		order[current++] = (uint8_t)LED_3;
}

/**
  * 
  * @brief ISR associated with Interrupt for GPIOA line. Correlated with purple buzzer.
  *
  * @param None
  *
  * @retval None
  *
  */
interrupt buzzer_pressedA(void)
{
	// Add to cycle order if this button has not already been pressed
	if (order[0] != LED_4 && order[1] != LED_4 && order[2] != LED_4 && order[3] != LED_4)
		order[current++] = (uint8_t)LED_4;
}

void main()
{

	// Resets all GPIO PIns
	GPIO_DeInit(GPIOA);
	GPIO_DeInit(GPIOB);
	GPIO_DeInit(GPIOC);
	GPIO_DeInit(GPIOD);

	// Initializes the LED pins as push-pull High-Level Logic output pins at 10 MHz
	GPIO_Init(GPIOC, LED_1 | LED_2 | LED_3 | LED_4, GPIO_MODE_OUT_PP_HIGH_FAST);

	// Initializes the buzzer pins as input floating interrupts 
	GPIO_Init(GPIOD, BUZZER_1, GPIO_MODE_IN_FL_IT);
	GPIO_Init(GPIOC, BUZZER_2, GPIO_MODE_IN_FL_IT);
	GPIO_Init(GPIOB, BUZZER_3, GPIO_MODE_IN_FL_IT);
	GPIO_Init(GPIOA, BUZZER_4, GPIO_MODE_IN_FL_IT);

	// Initializes pin associated with the cycle increment button as input floating no interrupt
	GPIO_Init(GPIOD, CYCLE_INCR, GPIO_MODE_IN_FL_NO_IT);

	// Sets the sensitivity of the interrupts to rising edge. I.e when a buzzer is initially pressed.
	EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOD, EXTI_SENSITIVITY_RISE_ONLY);
	EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOC, EXTI_SENSITIVITY_RISE_ONLY);
	EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOB, EXTI_SENSITIVITY_RISE_ONLY);
	EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOA, EXTI_SENSITIVITY_RISE_ONLY);

	// Sets software priority of the GPIOx Port interrupts to max possible, 3 this only lets interrupts to be interrupted by TLI, RESET, and TRAP
	ITC_SetSoftwarePriority(ITC_IRQ_PORTD, ITC_PRIORITYLEVEL_3);
	ITC_SetSoftwarePriority(ITC_IRQ_PORTC, ITC_PRIORITYLEVEL_3);
	ITC_SetSoftwarePriority(ITC_IRQ_PORTB, ITC_PRIORITYLEVEL_3);
	ITC_SetSoftwarePriority(ITC_IRQ_PORTA, ITC_PRIORITYLEVEL_3);

	// Sets the LED Pins to 0
	GPIO_Write(GPIOC, (uint8_t)0x00);

	// Enable All Interrupts
	rim();

	// Wait for interrupts
	wfi();

	// Main loop
	while (1)
	{
		// If the Cycle Increment Button is pressed then, begin cycling through the LEDs
		if ((GPIOD->IDR & (uint8_t)CYCLE_INCR) != 0)
			increment_cycle();
	}
}
