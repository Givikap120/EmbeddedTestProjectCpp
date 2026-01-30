#include "gpio/gpio_stm32.cpp"
#include "heartbeat.hpp"

int main()
{
	HAL_Init();

	Stm32Gpio led(GPIOA, GPIO_PIN_5);
	Heartbeat hb(led);

	while (true)
	{
		hb.tick();
		for (volatile int i = 0; i < 500000; ++i) {} // placeholder timing
	}
}
