#pragma once
#include <cstdint>

enum class GpioLevel : uint8_t
{
	Low = 0,
	High = 1
};

class IGpio
{
public:
	virtual void write(GpioLevel level) = 0;
	virtual GpioLevel read() const = 0;

	virtual ~IGpio() = default;
};
