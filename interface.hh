#ifndef INTERFACE_H
#define INTERFACE_H
#include <string>
#include <set>

std::string red(std::string string);

std::string green(std::string string);

std::string blue(std::string string);

int interface();

void clearScreen();

void pause();

void pause(bool show);

std::string mostraCategorias(const std::set<std::string> &categorias);

#endif