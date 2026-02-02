#pragma once

#include "gpio_interface.hpp"
#include <iostream>

class MockGpio final : public IGpio
{
public:
	void write(GpioLevel level) override
	{
		level_ = level;
		std::cout << "[HOST] GPIO -> "
			<< (level == GpioLevel::High ? "HIGH" : "LOW")
			<< "\n";
	}

	GpioLevel read() const override
	{
		return level_;
	}

private:
	GpioLevel level_ = GpioLevel::Low;
};
