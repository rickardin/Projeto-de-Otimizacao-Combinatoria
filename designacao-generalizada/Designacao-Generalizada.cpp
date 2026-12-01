#include "Designacao-Generalizada.hpp"

#include <cmath>
#include <random>

double avaliar(const GAP &problema, const vector<int> &solucao,
               const vector<double> &carga, double penalidade)
{
    double total = 0;
    for (int tarefa = 0; tarefa < problema.tarefas; tarefa++)
    {
        total += problema.lucro[solucao[tarefa]][tarefa];
    }

    for (int agente = 0; agente < problema.agentes; agente++)
    {
        if (carga[agente] > problema.capacidade[agente])
        {
            total -= penalidade * (carga[agente] - problema.capacidade[agente]);
        }
    }
    return total;
}

vector<int> resolver(const GAP &problema)
{
    mt19937 gerador(42);
    uniform_int_distribution<int> sorteiaTarefa(0, problema.tarefas - 1);
    uniform_int_distribution<int> sorteiaAgente(0, problema.agentes - 1);
    uniform_real_distribution<double> sorteiaProbabilidade(0.0, 1.0);

    vector<int> solucao(problema.tarefas, 0);
    vector<double> carga(problema.agentes, 0);

    for (int tarefa = 0; tarefa < problema.tarefas; tarefa++)
    {
        int escolhido = -1;
        double maiorLucro = -1e18;
        for (int agente = 0; agente < problema.agentes; agente++)
        {
            if (carga[agente] + problema.consumo[agente][tarefa] <= problema.capacidade[agente] &&
                problema.lucro[agente][tarefa] > maiorLucro)
            {
                maiorLucro = problema.lucro[agente][tarefa];
                escolhido = agente;
            }
        }

        if (escolhido == -1)
        {
            escolhido = 0;
            for (int agente = 1; agente < problema.agentes; agente++)
            {
                double excesso = carga[agente] + problema.consumo[agente][tarefa]
                                 - problema.capacidade[agente];
                double menorExcesso = carga[escolhido] + problema.consumo[escolhido][tarefa]
                                      - problema.capacidade[escolhido];
                if (excesso < menorExcesso)
                {
                    escolhido = agente;
                }
            }
        }

        solucao[tarefa] = escolhido;
        carga[escolhido] += problema.consumo[escolhido][tarefa];
    }

    const double penalidade = 1000.0;
    double valor = avaliar(problema, solucao, carga, penalidade);
    vector<int> melhor = solucao;
    double melhorValor = valor;
    double temperatura = 100.0;
    const double temperaturaMinima = 0.001;
    const double resfriamento = 0.999;

    while (temperatura > temperaturaMinima)
    {
        int tarefa = sorteiaTarefa(gerador);
        int agenteAntigo = solucao[tarefa];
        int agenteNovo = sorteiaAgente(gerador);
        if (agenteNovo != agenteAntigo)
        {
            solucao[tarefa] = agenteNovo;
            carga[agenteAntigo] -= problema.consumo[agenteAntigo][tarefa];
            carga[agenteNovo] += problema.consumo[agenteNovo][tarefa];

            double novoValor = avaliar(problema, solucao, carga, penalidade);
            double diferenca = novoValor - valor;
            if (diferenca >= 0 || sorteiaProbabilidade(gerador) < exp(diferenca / temperatura))
            {
                valor = novoValor;
                if (valor > melhorValor)
                {
                    melhorValor = valor;
                    melhor = solucao;
                }
            }
            else
            {
                solucao[tarefa] = agenteAntigo;
                carga[agenteNovo] -= problema.consumo[agenteNovo][tarefa];
                carga[agenteAntigo] += problema.consumo[agenteAntigo][tarefa];
            }
        }
        temperatura *= resfriamento;
    }
    return melhor;
}