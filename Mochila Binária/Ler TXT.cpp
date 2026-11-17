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

void Leitor_TXT::lerArquivo(string c)
{
    ifstream arquivo(c);
    string linha;

    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel abrir o arquivo: " + c << endl;
        return;
    }

    _valores.clear();
    _pesos.clear();

    if (!getline(arquivo, linha))
    {
        cerr << "Arquivo de entrada incompleto." << endl;
        return;
    }

    stringstream linhaCapacidade(linha);
    if (!(linhaCapacidade >> _capacidade) || _capacidade < 0)
    {
        cerr << "A primeira linha deve conter uma capacidade valida." << endl;
        return;
    }

    if (!getline(arquivo, linha))
    {
        cerr << "A segunda linha deve conter os valores dos itens." << endl;
        return;
    }

    stringstream linhaValores(linha);
    int valor;
    while (linhaValores >> valor)
    {
        if (valor < 0)
        {
            cerr << "Os valores dos itens nao podem ser negativos." << endl;
            return;
        }

        _valores.push_back(valor);
    }

    if (!getline(arquivo, linha))
    {
        cerr << "A terceira linha deve conter os pesos dos itens." << endl;
        return;
    }

    stringstream linhaPesos(linha);
    int peso;
    while (linhaPesos >> peso)
    {
        if (peso < 0)
        {
            cerr << "Os pesos dos itens nao podem ser negativos." << endl;
            return;
        }

        _pesos.push_back(peso);
    }

    if (_valores.size() != _pesos.size())
    {
        cerr << "A quantidade de valores deve ser igual a quantidade de pesos." << endl;
        return;
    }
}

//============================== Métodos da classe Leitor_TXT ==============================//
