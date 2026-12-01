#include "Criar CSV.hpp"

#include <fstream>
#include <iomanip>

bool Criar_CSV::criarArquivo(const string &caminho)
{
    ofstream arquivo(caminho);
    if (!arquivo.is_open())
    {
        return false;
    }
    arquivo << "Tipo,Indice,Agente,Tarefa,Lucro,Consumo,Carga,Capacidade\n";
    _caminho = caminho;
    return static_cast<bool>(arquivo);
}

bool Criar_CSV::finalizarArquivo(const GAP &problema, const vector<int> &solucao)
{
    if (_caminho.empty() || solucao.size() != static_cast<size_t>(problema.tarefas))
    {
        return false;
    }

    ofstream arquivo(_caminho, ios::app);
    if (!arquivo.is_open())
    {
        return false;
    }

    vector<double> carga(problema.agentes, 0.0);
    double lucroTotal = 0.0;
    for (int tarefa = 0; tarefa < problema.tarefas; tarefa++)
    {
        int agente = solucao[tarefa];
        if (agente < 0 || agente >= problema.agentes)
        {
            return false;
        }
        carga[agente] += problema.consumo[agente][tarefa];
        lucroTotal += problema.lucro[agente][tarefa];
        arquivo << "Tarefa," << tarefa << ',' << agente << ',' << tarefa << ','
                << problema.lucro[agente][tarefa] << ','
                << problema.consumo[agente][tarefa] << ",,\n";
    }

    arquivo << fixed << setprecision(2);
    for (int agente = 0; agente < problema.agentes; agente++)
    {
        arquivo << "Agente," << agente << ",,,,"
                << ',' << carga[agente] << ',' << problema.capacidade[agente] << '\n';
    }
    arquivo << "Resumo,,,," << lucroTotal << ",,,\n";
    return static_cast<bool>(arquivo);
}