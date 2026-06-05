#include <iostream>

int main(int argc, char *argv[])
{
	for (int i = 0; i < argc; i++)
	{
		std::cout << "Argumento n° " << i << ": " << argv[i] << std::endl;
	}

	std::cout << "Número de argumentos: " << argc << std::endl;
}
