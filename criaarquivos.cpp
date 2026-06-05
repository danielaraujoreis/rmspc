#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

void createTextFile(std::string, std::string);
void deleteFolder(std::string, bool);

void createTextFile(std::string name, std::string path = "")
{
	if (path == "")
	{
		std::ofstream outputFile(name);
		return;
	}
	if (!std::filesystem::exists(path))
	{
		std::filesystem::create_directory(path);
	}
	std::ofstream outputFile(path + name);
}

void deleteFolder(std::string path, bool recursive = false)
{
	if (!std::filesystem::exists(path))
	{
		std::cout << "The directory: " << path << " does not exists or could not be found.\n" << "Can not delete." << std::endl;
		return;
	}
	if (recursive)
	{
		std::filesystem::remove_all(path);
	}
	std::error_code error;
	if (error)
	{
		std::cout << "The directory is not empty. Can not delete." << std::endl;
	}
}

int main()
{
	deleteFolder("/home/daniel/Documentos/projetos/C++/rmspc/teste pasta/", true);
	deleteFolder("/home/daniel/Documentos/projetos/C++/rmspc/teste-pasta/", true);
	
	for (int i = 0; i <= 4; i++)
	{
		createTextFile("teste " + std::to_string(i), "/home/daniel/Documentos/projetos/C++/rmspc/teste pasta/");
	}
	for (int i = 0; i <= 3; i++)
	{
		createTextFile("teste recursivo " + std::to_string(i),
		"/home/daniel/Documentos/projetos/C++/rmspc/teste pasta/teste recursivo/");
	}

}
