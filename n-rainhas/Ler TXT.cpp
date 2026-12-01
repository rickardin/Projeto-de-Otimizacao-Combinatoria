#include "Ler TXT.hpp"

#include <fstream>

Leitor_TXT::Leitor_TXT()
    : _n(0)
{
}

bool Leitor_TXT::lerArquivo(const string &caminho)
{
    ifstream arquivo(caminho);
    if (!(arquivo >> _n) || _n <= 0)
    {
        return false;
    }

    string conteudoExtra;
    return !(arquivo >> conteudoExtra);
}

int Leitor_TXT::getN()
{
    return _n;
}