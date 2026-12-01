#pragma once

#include "Designacao-Generalizada.hpp"

#include <string>

using namespace std;

class Criar_CSV
{
private:
    string _caminho;

public:
    bool criarArquivo(const string &caminho);
    bool finalizarArquivo(const GAP &problema, const vector<int> &solucao);
};