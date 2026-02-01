#include "gpio/gpio_stm32.cpp"
#include "uart/uart_stm32.cpp"

#include "heartbeat.hpp"

extern UART_HandleTypeDef huart2;

int main()
{
	HAL_Init();

	Stm32Gpio led(GPIOA, GPIO_PIN_5);
	Stm32Uart uart(&huart2);

	Heartbeat hb(led, uart);

	while (true)
	{
		hb.tick();
		for (volatile int i = 0; i < 500000; ++i) {}
	}
}
