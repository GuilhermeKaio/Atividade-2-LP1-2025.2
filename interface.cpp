#include "interface.hh"
#include <iostream>
#include <string>
#include <set>

std::string red(std::string string)
{
    return "\033[31m" + string + "\033[0m";
}

std::string green(std::string string)
{
    return "\033[32m" + string + "\033[0m";
}

std::string blue(std::string string)
{
    return "\033[34m" + string + "\033[0m";
}

int interface()
{
    int option = 0;
    std::cout << "Escolha uma opção: \n";
    std::cout << "[1] Adicionar produtos \n";
    std::cout << "[2] Buscar produto por nome \n";
    std::cout << "[3] Listar produtos de uma categoria \n";
    std::cout << "[4] Calcular valor total do inventário \n";
    std::cout << "[5] Registrar venda \n";
    std::cout << "[0] Sair \n";
    std::cin >> option;
    return option;
}

void clearScreen()
{
    std::cout << "\e[1;1H\e[2J";
}

void pause()
{
    std::cout << "Aperte qualquer tecla para continuar... \n";
    std::cin.get();
}

void pause(bool show)
{
    if (show)
    {
        std::cout << "Aperte qualquer tecla para continuar... \n";
    }
    std::cin.get();
}

std::string mostraCategorias(const std::set<std::string> &categorias)
{
    int indice = 0;
    int option;
    std::cout << "Escolha uma categoria: \n";
    for (const std::string &categoria : categorias)
    {
        indice++;
        std::cout << "[" << indice << "] " << categoria << "\n";
    }
    std::cin >> option;
    if (option < 1 || option > static_cast<int>(categorias.size()))
    {
        return "";
    }
    auto categoria = std::next(categorias.begin(), option - 1);
    std::cout << *categoria << "\n";
    return *categoria;
}
