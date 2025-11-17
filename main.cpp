#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <list>
#include <stdexcept>
#include <iomanip>
#include "produto.hh"
#include "interface.hh"
using namespace std;

Produto *buscaProduto(const string nomeProduto, vector<Produto> &produtos)
{
    for (size_t i = 0; i < produtos.size(); ++i)
    {
        string nomeAtual = produtos[i].getNome();
        if (nomeAtual == nomeProduto)
        {
            return &produtos[i];
        }
    }
    return nullptr;
}

int main()
{

    vector<Produto> produtos;
    set<string> categorias;
    map<string, int> produtosPorCategories;
    map<string, double> precoTotalPorCategories;
    list<string> historico;

    cout << fixed << setprecision(2);

    int option = 1;

    while (option)
    {
        clearScreen();
        option = interface();
        switch (option)
        {
        // Adicionar produtos
        case 1:
        {
            clearScreen();
            string tempNome, tempCategoria, temp;
            double tempPreco;
            int tempEstoque;

            while (1)
            {
                cout << "Digite o nome do produto: ";
                getline(cin >> ws, tempNome);
                Produto *p = buscaProduto(tempNome, produtos);
                if (p == nullptr)
                {
                    break;
                }
                else
                {
                    clearScreen();
                    cout << "Produto " << blue(tempNome) << " ja cadastrado!\n";
                }
            }

            while (1)
            {
                cout << "Digite o preço do produto: ";
                cin >> temp;
                try
                {
                    tempPreco = stod(temp);
                    if (tempPreco <= 0)
                    {
                        throw invalid_argument("valor n pode ser negativo.");
                    }
                    break;
                }
                catch (const invalid_argument &e)
                {
                    cout << temp << " não é um valor valido." << endl;
                }
                catch (const out_of_range &e)
                {
                    cout << temp << " esta fora da faixa de valores validos." << endl;
                }
            }

            while (1)
            {
                cout << "Digite o quantidade do produto em estoque: ";
                cin >> temp;
                try
                {
                    tempEstoque = stoi(temp);
                    if (tempEstoque <= 0)
                    {
                        throw invalid_argument("valor n pode ser negativo.");
                    }
                    break;
                }
                catch (const invalid_argument &e)
                {
                    cout << temp << " não é um valor valido." << endl;
                }
                catch (const out_of_range &e)
                {
                    cout << temp << " esta fora da faixa de valores validos." << endl;
                }
            }
            cout << "Digite a categoria do produto: ";
            getline(cin >> ws, tempCategoria);

            produtos.push_back(Produto(tempNome, tempPreco, tempEstoque, tempCategoria));
            categorias.insert(tempCategoria);
            produtosPorCategories[tempCategoria]++;
            precoTotalPorCategories[tempCategoria] += tempPreco * tempEstoque;

            clearScreen();

            cout << green("Adicionado: ");
            cout << produtos[produtos.size() - 1] << "\n";

            pause();
            break;
        }

        // Buscar produto por nome
        case 2:
        {
            clearScreen();
            if (produtos.empty())
            {
                cout << red("Nenhum produto cadastrado.\n");
                pause(false);
            }
            else
            {
                string busca;
                int indice;
                cout << "Digite o nome do produto: ";
                getline(cin >> ws, busca);
                Produto *p = buscaProduto(busca, produtos);
                if (p != nullptr)
                {
                    cout << green("Produto encontrado: ")
                         << *p << "\n";
                }
                else
                {
                    cout << "Produto não encontrado.\n";
                }
            }
            pause();
            break;
        }

        // Listar produtos de uma categoria
        case 3:
        {
            clearScreen();
            if (produtos.empty())
            {
                cout << red("Nenhum produto cadastrado.\n");
            }
            else
            {
                string busca;
                int count = 0;
                while (1)
                {
                    clearScreen();

                    busca = mostraCategorias(categorias);
                    if (busca != "")
                        break;
                    clearScreen();
                    cout << red("Opção invalida! \n");
                    pause(false);
                    pause();
                }

                clearScreen();

                for (const auto &produto : produtos)
                {
                    if (produto.getCategoria() == busca)
                    {
                        count++;
                        cout << count << " - " << produto << "\n";
                    }
                }
                if (!count)
                {
                    cout << "Nenhum produto cadastrado nessa categoria.\n";
                }
            }
            pause(false);
            pause();
            break;
        }

        // Calcular valor total do inventário
        case 4:
        {
            clearScreen();
            if (produtos.empty())
            {
                cout << red("Nenhum produto cadastrado.\n");
            }
            else
            {
                double total = 0;
                for (const auto &preco : precoTotalPorCategories)
                {
                    total += preco.second;
                }
                cout << green("Valor total do inventário: ") << "R$" << total << "\n";
            }
            pause(false);
            pause();
            break;
        }

        // Registrar venda (remove do estoque e adiciona ao histórico)
        case 5:
        {
            clearScreen();
            if (produtos.empty())
            {
                cout << red("Nenhum produto cadastrado.\n");
                pause(false);
            }
            else
            {
                string busca;
                cout << "Digite o nome do produto: ";
                getline(cin >> ws, busca);
                Produto *p = buscaProduto(busca, produtos);
                if (p != nullptr)
                {
                    double valor = p->venda();
                    historico.push_front(p->getNome());
                    precoTotalPorCategories[p->getCategoria()] -= valor;
                    if (p->getEstoque() == 0)
                    {
                        produtosPorCategories[p->getCategoria()]--;
                    }
                    if (precoTotalPorCategories[p->getCategoria()] == 0)
                    {
                        categorias.erase(p->getCategoria());
                    }

                    cout << green("Produto vendido: ")
                         << *p << "\n";
                }
                else
                {
                    cout << "Produto não encontrado.\n";
                }
            }
            pause();
            break;
        }

        case 0:
            cout << "Saindo...\n";
            break;

        default:
        {
            clearScreen();
            cout
                << "Opção invalida! \n";
            pause(false);
            pause();
            break;
        }
        }
    }
}