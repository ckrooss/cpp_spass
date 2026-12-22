module;
#include <iostream>

export module bar;
export namespace bar
{
	void printLine(std::string_view sv)
	{
		std::cout << sv << std::endl;
	}
}


