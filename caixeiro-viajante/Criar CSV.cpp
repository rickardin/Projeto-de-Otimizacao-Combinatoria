#include "Criar CSV.hpp"

#include "Caixeiro-Viajante.hpp"

#include <cmath>
#include <fstream>
#include <iomanip>

bool Criar_CSV::criarArquivo(const string &caminho)
{
    ofstream arquivo(caminho);
    if (!arquivo.is_open())
    {
        return false;
    }
    arquivo << "Etapa,Ordem,Cidade,X,Y,Distancia acumulada\n";
    _caminho = caminho;
    return static_cast<bool>(arquivo);
}

bool Criar_CSV::finalizarArquivo(Caixeiro_Viajante &problema)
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

    vector<Cidade> cidades = problema.getCidades();
    vector<int> rotas[2] = {problema.getRotaInicial(), problema.getRotaFinal()};
    const string etapas[2] = {"Inicial", "Final"};
    arquivo << fixed << setprecision(6);
    for (int etapa = 0; etapa < 2; etapa++)
    {
        double acumulada = 0.0;
        for (size_t ordem = 0; ordem <= rotas[etapa].size(); ordem++)
        {
            int cidade = rotas[etapa][ordem % rotas[etapa].size()];
            if (ordem > 0)
            {
                int anterior = rotas[etapa][(ordem - 1) % rotas[etapa].size()];
                double dx = cidades[anterior].x - cidades[cidade].x;
                double dy = cidades[anterior].y - cidades[cidade].y;
                acumulada += sqrt(dx * dx + dy * dy);
            }
            arquivo << etapas[etapa] << ',' << ordem << ',' << cidade << ','
                    << cidades[cidade].x << ',' << cidades[cidade].y << ','
                    << acumulada << '\n';
        }
        arquivo << etapas[etapa] << "_total,,,,"
                << (etapa == 0 ? problema.getDistanciaInicial() : problema.getDistanciaFinal())
                << '\n';
    }
    return static_cast<bool>(arquivo);
}