#include "Ler TXT.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

//============================== Métodos da classe Leitor_TXT ==============================//

//============================== Construtor e Destrutor ==============================//

Leitor_TXT::Leitor_TXT()
{
    _capacidade = 0;
}

Leitor_TXT::~Leitor_TXT()
{
    _valores.clear();
    _pesos.clear();
}

//============================== Construtor e Destrutor ==============================//

//============================== Getters ==============================//

int Leitor_TXT::getCapacidade()
{
    return _capacidade;
}

vector<int> Leitor_TXT::getValores()
{
    return _valores;
}

vector<int> Leitor_TXT::getPesos()
{
    return _pesos;
}

//============================== Getters ==============================//

//============================== Métodos ==============================//

void Leitor_TXT::lerArquivo(string caminho)
{
    ifstream arquivo(caminho);
    string linha;

    if (!arquivo.is_open())
    {
        throw runtime_error("Nao foi possivel abrir o arquivo: " + caminho);
    }

    _valores.clear();
    _pesos.clear();

    if (!getline(arquivo, linha))
    {
        throw runtime_error("Arquivo de entrada incompleto.");
    }

    stringstream linhaCapacidade(linha);
    if (!(linhaCapacidade >> _capacidade) || _capacidade < 0)
    {
        throw runtime_error("A primeira linha deve conter uma capacidade valida.");
    }

    if (!getline(arquivo, linha))
    {
        throw runtime_error("A segunda linha deve conter os valores dos itens.");
    }

    stringstream linhaValores(linha);
    int valor;
    while (linhaValores >> valor)
    {
        if (valor < 0)
        {
            throw runtime_error("Os valores dos itens nao podem ser negativos.");
        }

        _valores.push_back(valor);
    }

    if (!getline(arquivo, linha))
    {
        throw runtime_error("A terceira linha deve conter os pesos dos itens.");
    }

    stringstream linhaPesos(linha);
    int peso;
    while (linhaPesos >> peso)
    {
        if (peso < 0)
        {
            throw runtime_error("Os pesos dos itens nao podem ser negativos.");
        }

        _pesos.push_back(peso);
    }

    if (_valores.size() != _pesos.size())
    {
        throw runtime_error("A quantidade de valores deve ser igual a quantidade de pesos.");
    }
}

//============================== Métodos da classe Leitor_TXT ==============================//
