#pragma once

#include "Caixeiro-Viajante.hpp"

#include <string>
#include <vector>

using namespace std;

class Leitor_TXT
{
private:
    vector<Cidade> _cidades;

public:
    bool lerArquivo(const string &caminho);
    vector<Cidade> getCidades();
};