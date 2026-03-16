#include "ClassHeader.hpp"

void BarOne::PrintFive() const
{
	::printf_s("%d", Five());
}

void BarOne::Print()
{
	if (val > Five()) {
		for (size_t i = Five(); i < val; i++)
		{
			printf_s("%d\n", i);
		}
	}
	else {
		printf_s("Nothing to print\n");
	}
}

int BarOne::number{};
