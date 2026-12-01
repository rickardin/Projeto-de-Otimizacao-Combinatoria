#include "Ler TXT.hpp"

#include <fstream>

bool Leitor_TXT::lerArquivo(const string &caminho)
{
    ifstream arquivo(caminho);
    int quantidade;
    if (!(arquivo >> quantidade) || quantidade < 3)
    {
        return false;
    }

    _cidades.clear();
    _cidades.reserve(quantidade);
    for (int i = 0; i < quantidade; i++)
    {
        Cidade cidade;
        if (!(arquivo >> cidade.x >> cidade.y))
        {
            return false;
        }
        _cidades.push_back(cidade);
    }

    string conteudoExtra;
    return !(arquivo >> conteudoExtra);
}

vector<Cidade> Leitor_TXT::getCidades()
{
    return _cidades;
}