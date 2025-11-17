#include "produto.hh"
#include "interface.hh"
#include <string>
#include <iostream>

Produto::Produto(std::string nome, double preco, int estoque, std::string categoria)
{
    this->nome = nome;
    this->preco = preco;
    this->estoque = estoque;
    this->categoria = categoria;
}

std::string Produto::getNome() const
{
    return nome;
}

double Produto::getPreco() const
{
    return preco;
}

int Produto::getEstoque() const
{
    return estoque;
}

std::string Produto::getCategoria() const
{
    return categoria;
}

double Produto::venda(){
    estoque--;
    return preco;
}

std::ostream &operator<<(std::ostream &os, const Produto &produto)
{
    os << blue(produto.nome) << " por R$ " << produto.preco
       << " na categoria " << produto.categoria << " com " << produto.estoque << " unidades";
    return os;
}
