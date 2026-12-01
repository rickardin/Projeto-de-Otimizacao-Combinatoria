#include "Ler TXT.hpp"

#include <fstream>

bool Leitor_TXT::lerArquivo(const string &caminho)
{
    ifstream arquivo(caminho);
    if (!(arquivo >> _problema.agentes >> _problema.tarefas) ||
        _problema.agentes <= 0 || _problema.tarefas <= 0)
    {
        return false;
    }

    _problema.capacidade.resize(_problema.agentes);
    for (double &capacidade : _problema.capacidade)
    {
        if (!(arquivo >> capacidade) || capacidade < 0)
        {
            return false;
        }
    }

    _problema.lucro.assign(_problema.agentes, vector<double>(_problema.tarefas));
    _problema.consumo.assign(_problema.agentes, vector<double>(_problema.tarefas));
    for (int agente = 0; agente < _problema.agentes; agente++)
    {
        for (int tarefa = 0; tarefa < _problema.tarefas; tarefa++)
        {
            if (!(arquivo >> _problema.lucro[agente][tarefa]))
            {
                return false;
            }
        }
    }
    for (int agente = 0; agente < _problema.agentes; agente++)
    {
        for (int tarefa = 0; tarefa < _problema.tarefas; tarefa++)
        {
            if (!(arquivo >> _problema.consumo[agente][tarefa]) ||
                _problema.consumo[agente][tarefa] < 0)
            {
                return false;
            }
        }
    }

    string conteudoExtra;
    return !(arquivo >> conteudoExtra);
}

GAP Leitor_TXT::getProblema()
{
    return _problema;
}