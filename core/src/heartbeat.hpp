#pragma once
#include "gpio/gpio_interface.hpp"
#include "uart/uart_interface.hpp"
#include <cstring>

class Heartbeat
{
public:
	Heartbeat(IGpio& led, IUart& uart)
		: m_led(led), m_uart(uart)
	{
	}

	void tick()
	{
		auto current = m_led.read();

		auto next = current == GpioLevel::High
			? GpioLevel::Low
			: GpioLevel::High;

		m_led.write(next);

		char buffer[32];
		snprintf(buffer, sizeof(buffer),
			"Iteration #%d: LED %s\r\n",
			m_counter + 1,
			(next == GpioLevel::High) ? "ON" : "OFF");

		m_uart.write(reinterpret_cast<const uint8_t*>(buffer), strlen(buffer));

		++m_counter;
	}

private:
	uint32_t m_counter = 0;

	IGpio& m_led;
	IUart& m_uart;
};
