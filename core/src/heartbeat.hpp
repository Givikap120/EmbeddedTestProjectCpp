#pragma once
#include "gpio/gpio_iface.hpp"

class Heartbeat
{
public:
	explicit Heartbeat(IGpio& led)
		: led_(led)
	{
	}

	void tick()
	{
		auto current = led_.read();
		led_.write(current == GpioLevel::High
			? GpioLevel::Low
			: GpioLevel::High);
	}

private:
	IGpio& led_;
};
