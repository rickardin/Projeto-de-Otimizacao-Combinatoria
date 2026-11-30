#include "Ler TXT.hpp"
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

namespace
{
bool lerInteiro(string linha, int &valor)
{
    stringstream fluxo(linha);
    string extra;

    if (!(fluxo >> valor) || (fluxo >> extra))
    {
        return false;
    }

    return true;
}

bool lerCoordenadas(string linha, vector<double> &coordenadas)
{
    for (size_t i = 0; i < linha.size(); i++)
    {
        if (linha[i] == ',')
        {
            linha[i] = '.';
        }
    }

    stringstream fluxo(linha);
    string valorTexto;
    while (fluxo >> valorTexto)
    {
        stringstream fluxoValor(valorTexto);
        double valor;
        string extra;

        if (!(fluxoValor >> valor) || (fluxoValor >> extra) || !isfinite(valor))
        {
            return false;
        }

        coordenadas.push_back(valor);
    }

    return !coordenadas.empty();
}
}

//============================== Métodos da classe Leitor_TXT ==============================//

//============================== Construtor e Destrutor ==============================//

Leitor_TXT::Leitor_TXT()
{
    _numeroPontosASeremConectados = 0;
    _numeroTotalDeConexoes = 0;
    _conexoesMaximasPorComponente = 0;
}

Leitor_TXT::~Leitor_TXT()
{
    _posicoesX.clear();
    _posicoesY.clear();
}

//============================== Construtor e Destrutor ==============================//

//============================== Getters ==============================//

int Leitor_TXT::getNumeroPontosASeremConectados()
{
    return _numeroPontosASeremConectados;
}

int Leitor_TXT::getNumeroTotalDeConexoes()
{
    return _numeroTotalDeConexoes;
}

int Leitor_TXT::getConexoesMaximasPorComponente()
{
    return _conexoesMaximasPorComponente;
}

vector<double> Leitor_TXT::getPosicoesX()
{
    return _posicoesX;
}

vector<double> Leitor_TXT::getPosicoesY()
{
    return _posicoesY;
}

//============================== Getters ==============================//

//============================== Métodos ==============================//

bool Leitor_TXT::lerArquivo(string c)
{
    ifstream arquivo(c);
    string linha;

    _numeroPontosASeremConectados = 0;
    _numeroTotalDeConexoes = 0;
    _conexoesMaximasPorComponente = 0;
    _posicoesX.clear();
    _posicoesY.clear();

    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel abrir o arquivo: " << c << endl;
        return false;
    }

    int numeroPontos;
    int numeroConexoes;
    int conexoesMaximas;
    if (!getline(arquivo, linha) || !lerInteiro(linha, numeroPontos) ||
        numeroPontos <= 0)
    {
        cerr << "A primeira linha deve conter um número positivo de pontos." << endl;
        return false;
    }

    if (!getline(arquivo, linha) || !lerInteiro(linha, numeroConexoes) ||
        numeroConexoes < 0)
    {
        cerr << "A segunda linha deve conter um número válido de conexões." << endl;
        return false;
    }

    if (!getline(arquivo, linha) || !lerInteiro(linha, conexoesMaximas) ||
        conexoesMaximas <= 0)
    {
        cerr << "A terceira linha deve conter um limite máximo positivo." << endl;
        return false;
    }

    vector<double> posicoesX;
    vector<double> posicoesY;
    if (!getline(arquivo, linha) || !lerCoordenadas(linha, posicoesX) ||
        posicoesX.size() != static_cast<size_t>(numeroPontos))
    {
        cerr << "A quarta linha deve conter a coordenada X de cada componente." << endl;
        return false;
    }

    if (!getline(arquivo, linha) || !lerCoordenadas(linha, posicoesY) ||
        posicoesY.size() != static_cast<size_t>(numeroPontos))
    {
        cerr << "A quinta linha deve conter a coordenada Y de cada componente." << endl;
        return false;
    }

    while (getline(arquivo, linha))
    {
        if (linha.find_first_not_of(" \t\r\n") != string::npos)
        {
            cerr << "O arquivo contém dados além das cinco linhas esperadas." << endl;
            return false;
        }
    }

    _numeroPontosASeremConectados = numeroPontos;
    _numeroTotalDeConexoes = numeroConexoes;
    _conexoesMaximasPorComponente = conexoesMaximas;
    _posicoesX = posicoesX;
    _posicoesY = posicoesY;
    return true;
}

//============================== Métodos da classe Leitor_TXT ==============================//