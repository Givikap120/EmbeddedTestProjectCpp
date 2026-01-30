#include "gpio/gpio_mock.cpp"
#include "src/heartbeat.hpp"
#include <thread>
#include <chrono>

int main()
{
	MockGpio gpio;
	Heartbeat hb(gpio);

	for (int i = 0; i < 5; ++i)
	{
		hb.tick();
		std::this_thread::sleep_for(std::chrono::milliseconds(500));
	}
}
