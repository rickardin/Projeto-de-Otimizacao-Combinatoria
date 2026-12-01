#pragma once

#include <vector>

using namespace std;

struct GAP
{
    int agentes;
    int tarefas;
    vector<vector<double>> lucro;
    vector<vector<double>> consumo;
    vector<double> capacidade;
};

double avaliar(const GAP &problema, const vector<int> &solucao,
               const vector<double> &carga, double penalidade);
vector<int> resolver(const GAP &problema);