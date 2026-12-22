module;
export module bar;
import std;
export namespace bar
{
	void printLine(std::string_view sv)
	{
		std::cout << sv << std::endl;
	}
}


