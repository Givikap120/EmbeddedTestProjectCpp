#pragma once

#include "gpio_interface.hpp"

#include <stm32f4xx_hal.h>

class Stm32Gpio final : public IGpio
{
public:
	Stm32Gpio(GPIO_TypeDef* port, uint16_t pin)
		: port_(port), pin_(pin)
	{
	}

	void write(GpioLevel level) override
	{
		HAL_GPIO_WritePin(
			port_,
			pin_,
			level == GpioLevel::High ? GPIO_PIN_SET : GPIO_PIN_RESET
		);
	}

	GpioLevel read() const override
	{
		return HAL_GPIO_ReadPin(port_, pin_) == GPIO_PIN_SET
			? GpioLevel::High
			: GpioLevel::Low;
	}

private:
	GPIO_TypeDef* port_;
	uint16_t pin_ = 0;
};
