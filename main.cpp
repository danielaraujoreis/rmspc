//Até o momento está funcionando
//Adicionar uma flag -d (dry-run) para simular todas as alterações dos arquivos sem realmente fazê-los
//Adicionar sistema para tratar colisões (arquivo 1.txt e arquivo_1.txt na mesma pasta)
//Adicionar capacidade para trocar os padrões de substituição de espaços (usar "_" em vez de "-")
//Adicionar função de pintar saída de log para verde e vermelho?
//Verificar otimização (o programa processa TODOS os arquivos, mesmo os que não tem espaços (não há uma verificação antes))

#include <iostream>
#include <filesystem>
#include <algorithm>
#include <string>
#include <vector>
#include <stack>
namespace fs = std::filesystem;

struct programArgs;
void removeSpace(fs::path&);
void printArguments(int, char *);
programArgs manageArgs(int, char *);
bool hasSpace(fs::path&);

void removeSpace(fs::path& path)
{
	//Verificação para pasta passada com / (pasta\ para\ renomear/)
	if (path.filename().empty())
	{
		path = path.parent_path();
	}

	std::string oldName = path.filename();
	std::string newName = oldName;
	std::replace(newName.begin(), newName.end(), ' ', '-');

	if (newName != oldName)
	{
		fs::rename(path, path.parent_path() / newName);
		std::cout << "O arquivo " << path << " foi alterado." << std::endl;
		return;
	}
	std::cout << "O arquivo " << path << " não foi alterado." << std::endl;
}

void printArguments(int argNumber, char* argValue[])
{
	for (int i = 0; i < argNumber; i++)
	{
		std::cout << "Argumento n° " << i << ": " << argValue[i] << std::endl;
	}

	std::cout << "Número de argumentos: " << argNumber << std::endl;
}

struct programArgs
{
	bool recursive = false;
	std::vector<fs::path> files;
};
programArgs args;

programArgs manageArgs(int argc, char *argv[])
{
	//Para cada argumento depois do nome do programa:
	for (int i = 1; i < argc; i++)
	{
		std::string arg = argv[i];
		bool isLabel = false;
		//Verifica se é uma label do tipo "-comando" ou um arquivo
		if (arg[0] == '-')
		{
			isLabel = true;
		}
		if (arg == "-r" && isLabel)
		{
			args.recursive = true;
			continue;
		}
		if (arg == "--help" && isLabel)
		{
			std::cout << "Help function!" << std::endl;
			continue;
		}
		if (!isLabel)
		{
			args.files.push_back(arg);
			continue;
		}
	}
	return args;
}

bool hasSpace(fs::path& path)
{
	if (path.has_relative_path() && path.filename().empty()) {
        path = path.parent_path().filename();
    }
	std::string stringPath = path.filename().string();
	for (char character : stringPath)
	{
		if (character == ' ')
		{
			return true;
		}
	}
	return false;
}

int main(int argc, char *argv[])
{
	std::stack<fs::path> dirStack;
	std::vector<fs::path> filesToRename;
	std::vector<fs::path> foldersToRename;

	args = manageArgs(argc, argv);
	if (args.recursive)
	{
		//Looping para cada argumento de arquivos;
		for (fs::path root : args.files)
		{
			if (fs::is_directory(root))
			{
				dirStack.push(root);
				if (hasSpace(root))
				{
					foldersToRename.push_back(root);
					//DEBUG
					std::cout << "A pasta: " << root.string() << " foi adicionada a lista."<< std::endl;
				}
			}
			else
			{
				removeSpace(root);
			}
			while (!dirStack.empty())
			{
				fs::path currentPath = dirStack.top();
				dirStack.pop();

				for (const auto& entry : fs::directory_iterator(currentPath))
				{
					fs::path entryPath;
					if (entry.is_directory())
					{
						entryPath = entry.path();
						if (hasSpace(entryPath))
						{
							foldersToRename.push_back(entryPath);
							//DEBUG
							std::cout << "A pasta: " << entryPath.string() << " foi adicionada a lista."<< std::endl;
						}
						dirStack.push(entryPath);
					}
					else
					{
						entryPath = entry.path();
						if (hasSpace(entryPath))
						{
							filesToRename.push_back(entryPath);
							//DEBUG
							std::cout << "O arquivo: " << entryPath.string() << " foi adicionado a lista."<< std::endl;
						}
						
					}
				}
			}
		}
		for (fs::path entry :filesToRename)
		{
			removeSpace(entry);
		}
		for (int i = foldersToRename.size() - 1; i >= 0; i--)
		{
			removeSpace(foldersToRename[i]);
		}
	}
	if (!args.recursive)
	{
		for (auto i : args.files)
		{
			if (hasSpace(i))
			{
				removeSpace(i);
			}
		}
	}

	//DEBUG
	//printArguments(argc, argv);
	//std::cout << "recursivo: " << args.recursive << std::endl;
	return 0;
}