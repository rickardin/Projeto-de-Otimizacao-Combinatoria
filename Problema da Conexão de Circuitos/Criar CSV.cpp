#include "Criar CSV.hpp"
#include "Conexao-de-Circuitos.hpp"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

//============================== Métodos da classe Criar_CSV ==============================//

//============================== Construtor e Destrutor ==============================//

Criar_CSV::Criar_CSV()
{
    _caminho = "";
}

Criar_CSV::~Criar_CSV()
{
    _caminho.clear();
}

//============================== Construtor e Destrutor ==============================//

//============================== Métodos ==============================//

bool Criar_CSV::criarArquivo(string c)
{
    ofstream arquivo(c);

    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel criar o arquivo: " << c << endl;
        return false;
    }

    arquivo << "Componente 1,X 1,Y 1,Componente 2,X 2,Y 2,Distancia" << endl;
    if (!arquivo)
    {
        cerr << "Nao foi possivel escrever no arquivo: " << c << endl;
        return false;
    }

    _caminho = c;
    return true;
}

bool Criar_CSV::finalizarArquivo(Conexao_de_Circuitos &conexao)
{
    if (_caminho.empty())
    {
        cerr << "O arquivo CSV ainda nao foi criado." << endl;
        return false;
    }

    ofstream arquivo(_caminho, ios::app);
    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel abrir o arquivo CSV: " << _caminho << endl;
        return false;
    }

    vector<Componente> componentes = conexao.getComponentes();
    vector<pair<int, int>> conexoes = conexao.getConexoes();
    double distanciaTotal = 0.0;

    arquivo << fixed << setprecision(8);
    for (size_t i = 0; i < conexoes.size(); i++)
    {
        int idComponente1 = conexoes[i].first;
        int idComponente2 = conexoes[i].second;
        if (idComponente1 < 0 || idComponente2 < 0 ||
            idComponente1 >= static_cast<int>(componentes.size()) ||
            idComponente2 >= static_cast<int>(componentes.size()))
        {
            cerr << "Uma conexão possui um componente inválido." << endl;
            return false;
        }

        Componente componente1 = componentes[idComponente1];
        Componente componente2 = componentes[idComponente2];
        double distancia = hypot(
            componente1.getPosX() - componente2.getPosX(),
            componente1.getPosY() - componente2.getPosY());
        distanciaTotal += distancia;

        arquivo << idComponente1 + 1 << ","
                << componente1.getPosX() << ","
                << componente1.getPosY() << ","
                << idComponente2 + 1 << ","
                << componente2.getPosX() << ","
                << componente2.getPosY() << ","
                << distancia << endl;
    }

    arquivo << endl;
    arquivo << "Total de pontos," << conexao.getNumeroPontosASeremConectados() << endl;
    arquivo << "Total de conexoes," << conexoes.size() << endl;
    arquivo << "Distancia total," << distanciaTotal << endl;

    if (!arquivo)
    {
        cerr << "Ocorreu um erro ao escrever no arquivo CSV." << endl;
        return false;
    }

    return true;
}

//============================== Métodos da classe Criar_CSV ==============================//