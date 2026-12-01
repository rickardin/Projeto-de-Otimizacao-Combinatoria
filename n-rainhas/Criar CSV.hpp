#pragma once

#include <string>

using namespace std;

class N_Rainhas;

class Criar_CSV
{
private:
    string _caminho;

public:
    bool criarArquivo(const string &caminho);
    bool finalizarArquivo(N_Rainhas &problema);
};