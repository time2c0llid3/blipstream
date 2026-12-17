#include <iostream>

#include "wire.h"

namespace Port
{
	constexpr const char* order{ "14300" };
	constexpr const char* market{ "14200" };
}

int main()
{
	Wire market_wire(Port::market);
	market_wire.send_data();
	std::cout << "Hello, world!\n";
	return 0;
}
