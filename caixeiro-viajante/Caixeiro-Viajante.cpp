#include "Caixeiro-Viajante.hpp"

#include <algorithm>
#include <cmath>

Caixeiro_Viajante::Caixeiro_Viajante(const vector<Cidade> &cidades)
    : _cidades(cidades)
{
}

double Caixeiro_Viajante::distancia(Cidade a, Cidade b)
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double Caixeiro_Viajante::calcularDistancia(const vector<int> &rota)
{
    double total = 0;
    int quantidade = static_cast<int>(rota.size());
    for (int i = 0; i < quantidade; i++)
    {
        int proxima = (i + 1) % quantidade;
        total += _distancias[rota[i]][rota[proxima]];
    }
    return total;
}

vector<int> Caixeiro_Viajante::montarRota()
{
    int quantidade = static_cast<int>(_distancias.size());
    vector<int> rota;
    vector<bool> visitada(quantidade, false);
    int atual = 0;
    rota.push_back(atual);
    visitada[atual] = true;

    for (int i = 1; i < quantidade; i++)
    {
        int proxima = -1;
        double menor = 1e18;
        for (int cidade = 0; cidade < quantidade; cidade++)
        {
            if (!visitada[cidade] && _distancias[atual][cidade] < menor)
            {
                menor = _distancias[atual][cidade];
                proxima = cidade;
            }
        }
        rota.push_back(proxima);
        visitada[proxima] = true;
        atual = proxima;
    }
    return rota;
}

void Caixeiro_Viajante::melhorar(vector<int> &rota)
{
    int quantidade = static_cast<int>(rota.size());
    bool mudou = true;
    while (mudou)
    {
        mudou = false;
        for (int i = 0; i < quantidade - 2; i++)
        {
            for (int j = i + 2; j < quantidade; j++)
            {
                if (i == 0 && j == quantidade - 1)
                {
                    continue;
                }

                int a = rota[i];
                int b = rota[i + 1];
                int c = rota[j];
                int d = rota[(j + 1) % quantidade];
                double antiga = _distancias[a][b] + _distancias[c][d];
                double nova = _distancias[a][c] + _distancias[b][d];
                if (nova < antiga)
                {
                    reverse(rota.begin() + i + 1, rota.begin() + j + 1);
                    mudou = true;
                }
            }
        }
    }
}

void Caixeiro_Viajante::resolver()
{
    int quantidade = static_cast<int>(_cidades.size());
    _distancias.assign(quantidade, vector<double>(quantidade, 0.0));
    for (int i = 0; i < quantidade; i++)
    {
        for (int j = 0; j < quantidade; j++)
        {
            _distancias[i][j] = distancia(_cidades[i], _cidades[j]);
        }
    }

    _rotaInicial = montarRota();
    _rotaFinal = _rotaInicial;
    melhorar(_rotaFinal);
}

vector<Cidade> Caixeiro_Viajante::getCidades()
{
    return _cidades;
}

vector<int> Caixeiro_Viajante::getRotaInicial()
{
    return _rotaInicial;
}

vector<int> Caixeiro_Viajante::getRotaFinal()
{
    return _rotaFinal;
}

double Caixeiro_Viajante::getDistanciaInicial()
{
    return calcularDistancia(_rotaInicial);
}

double Caixeiro_Viajante::getDistanciaFinal()
{
    return calcularDistancia(_rotaFinal);
}