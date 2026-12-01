#include "N-Rainhas.hpp"

N_Rainhas::N_Rainhas(int n)
    : _n(n), _total(0)
{
}

void N_Rainhas::resolver(int linha, vector<int> &posicoes,
                         vector<bool> &colunas, vector<bool> &diag1,
                         vector<bool> &diag2)
{
    if (linha == _n)
    {
        _total++;
        if (_primeiraSolucao.empty())
        {
            _primeiraSolucao = posicoes;
        }
        return;
    }

    for (int coluna = 0; coluna < _n; coluna++)
    {
        int diagonal1 = linha - coluna + _n - 1;
        int diagonal2 = linha + coluna;
        if (colunas[coluna] || diag1[diagonal1] || diag2[diagonal2])
        {
            continue;
        }

        posicoes[linha] = coluna;
        colunas[coluna] = true;
        diag1[diagonal1] = true;
        diag2[diagonal2] = true;

        resolver(linha + 1, posicoes, colunas, diag1, diag2);

        colunas[coluna] = false;
        diag1[diagonal1] = false;
        diag2[diagonal2] = false;
    }
}

void N_Rainhas::calcular()
{
    _total = 0;
    _primeiraSolucao.clear();
    vector<int> posicoes(_n, -1);
    vector<bool> colunas(_n, false);
    vector<bool> diag1(2 * _n - 1, false);
    vector<bool> diag2(2 * _n - 1, false);
    resolver(0, posicoes, colunas, diag1, diag2);
}

int N_Rainhas::getN()
{
    return _n;
}

unsigned long long N_Rainhas::getTotalSolucoes()
{
    return _total;
}

vector<int> N_Rainhas::getPrimeiraSolucao()
{
    return _primeiraSolucao;
}