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

		const char* msg = (next == GpioLevel::High)
			? "LED ON\r\n"
			: "LED OFF\r\n";

		m_uart.write(reinterpret_cast<const uint8_t*>(msg), strlen(msg));
	}

private:
	IGpio& m_led;
	IUart& m_uart;
};
