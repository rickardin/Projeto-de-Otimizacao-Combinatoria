#pragma once

#include <string>

using namespace std;

class Caixeiro_Viajante;

class Criar_CSV
{
private:
    string _caminho;

public:
    bool criarArquivo(const string &caminho);
    bool finalizarArquivo(Caixeiro_Viajante &problema);
};