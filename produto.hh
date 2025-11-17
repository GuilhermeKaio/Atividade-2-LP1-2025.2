#ifndef PRODUTO_H
#define PRODUTO_H
#include <string>
#include <iostream>

class Produto
{
private:
    std::string nome;
    double preco;
    int estoque;
    std::string categoria;

public:
    Produto(std::string nome, double preco, int estoque, std::string categoria);
    std::string getNome() const;
    double getPreco() const;
    int getEstoque() const;
    std::string getCategoria() const;
    double venda();
    friend std::ostream &operator<<(std::ostream &os, const Produto &prod);
};

#endif