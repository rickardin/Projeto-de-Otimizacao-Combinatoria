#pragma once

#include <vector>

using namespace std;

class N_Rainhas
{
private:
    int _n;
    unsigned long long _total;
    vector<int> _primeiraSolucao;

    void resolver(int linha, vector<int> &posicoes,
                  vector<bool> &colunas, vector<bool> &diag1,
                  vector<bool> &diag2);

public:
    explicit N_Rainhas(int n);
    void calcular();
    int getN();
    unsigned long long getTotalSolucoes();
    vector<int> getPrimeiraSolucao();
};