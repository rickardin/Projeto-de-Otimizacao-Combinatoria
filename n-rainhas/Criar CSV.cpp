#include "Criar CSV.hpp"

#include "N-Rainhas.hpp"

#include <fstream>

bool Criar_CSV::criarArquivo(const string &caminho)
{
    ofstream arquivo(caminho);
    if (!arquivo.is_open())
    {
        return false;
    }

    arquivo << "N,Total de solucoes,Primeira solucao (coluna por linha)\n";
    _caminho = caminho;
    return static_cast<bool>(arquivo);
}

bool Criar_CSV::finalizarArquivo(N_Rainhas &problema)
{
    if (_caminho.empty())
    {
        return false;
    }

    ofstream arquivo(_caminho, ios::app);
    if (!arquivo.is_open())
    {
        return false;
    }

    vector<int> solucao = problema.getPrimeiraSolucao();
    arquivo << problema.getN() << ',' << problema.getTotalSolucoes() << ",\"";
    for (size_t i = 0; i < solucao.size(); i++)
    {
        if (i > 0)
        {
            arquivo << ';';
        }
        arquivo << solucao[i];
    }
    arquivo << '"' << '\n';
    return static_cast<bool>(arquivo);
}