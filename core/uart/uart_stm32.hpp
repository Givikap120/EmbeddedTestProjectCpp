#pragma once

#include "uart_interface.hpp"
#include <stm32f4xx_hal.h>

class Stm32Uart final : public IUart
{
public:
	explicit Stm32Uart(UART_HandleTypeDef* handle)
		: handle_(handle)
	{
	}

	void write(const uint8_t* data, std::size_t size) override
	{
		HAL_UART_Transmit(handle_, const_cast<uint8_t*>(data), size, HAL_MAX_DELAY);
	}

private:
	UART_HandleTypeDef* handle_;
};
