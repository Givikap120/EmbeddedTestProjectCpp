#pragma once
#include <cstddef>
#include <cstdint>

class IUart
{
public:
	virtual ~IUart() = default;

	virtual void write(const uint8_t* data, std::size_t size) = 0;
};
