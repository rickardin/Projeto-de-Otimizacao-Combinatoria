#pragma once

#include <vector>

using namespace std;

struct Cidade
{
    double x;
    double y;
};

class Caixeiro_Viajante
{
private:
    vector<Cidade> _cidades;
    vector<vector<double>> _distancias;
    vector<int> _rotaInicial;
    vector<int> _rotaFinal;

    double distancia(Cidade a, Cidade b);
    double calcularDistancia(const vector<int> &rota);
    vector<int> montarRota();
    void melhorar(vector<int> &rota);

public:
    explicit Caixeiro_Viajante(const vector<Cidade> &cidades);
    void resolver();
    vector<Cidade> getCidades();
    vector<int> getRotaInicial();
    vector<int> getRotaFinal();
    double getDistanciaInicial();
    double getDistanciaFinal();
};