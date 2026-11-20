#include "Ler TXT.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

//============================== Métodos da classe Leitor_TXT ==============================//

//============================== Construtor e Destrutor ==============================//

Leitor_TXT::Leitor_TXT()
{
    _capacidadeMaxima = 0;
    _quantidadeItens = 0;
}

Leitor_TXT::~Leitor_TXT()
{
    _tamanhoItens.clear();
}

//============================== Construtor e Destrutor ==============================//

//============================== Getters ==============================//

int Leitor_TXT::getCapacidadeMaxima()
{
    return _capacidadeMaxima;
}

int Leitor_TXT::getQuantidadeItens()
{
    return _quantidadeItens;
}

vector<int> Leitor_TXT::getTamanhoItens()
{
    return _tamanhoItens;
}

//============================== Getters ==============================//

//============================== Métodos ==============================//

void Leitor_TXT::lerArquivo(string c)
{
    ifstream arquivo(c);
    string linha;

    _capacidadeMaxima = 0;
    _quantidadeItens = 0;
    _tamanhoItens.clear();

    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel abrir o arquivo: " + c << endl;
        return;
    }

    if (!getline(arquivo, linha))
    {
        cerr << "Arquivo de entrada incompleto." << endl;
        return;
    }

    stringstream linhaCapacidade(linha);
    if (!(linhaCapacidade >> _capacidadeMaxima) || _capacidadeMaxima <= 0)
    {
        cerr << "A primeira linha deve conter uma capacidade maxima positiva." << endl;
        _capacidadeMaxima = 0;
        return;
    }

    if (!getline(arquivo, linha))
    {
        cerr << "A segunda linha deve conter a quantidade de itens." << endl;
        _capacidadeMaxima = 0;
        return;
    }

    stringstream linhaQuantidade(linha);
    if (!(linhaQuantidade >> _quantidadeItens) || _quantidadeItens < 0)
    {
        cerr << "A segunda linha deve conter uma quantidade valida de itens." << endl;
        _capacidadeMaxima = 0;
        _quantidadeItens = 0;
        return;
    }

    if (!getline(arquivo, linha))
    {
        cerr << "A terceira linha deve conter os tamanhos dos itens." << endl;
        _capacidadeMaxima = 0;
        _quantidadeItens = 0;
        return;
    }

    stringstream linhaTamanhos(linha);
    int tamanho;
    while (linhaTamanhos >> tamanho)
    {
        if (tamanho <= 0)
        {
            cerr << "Os tamanhos dos itens devem ser positivos." << endl;
            _capacidadeMaxima = 0;
            _quantidadeItens = 0;
            _tamanhoItens.clear();
            return;
        }
        _tamanhoItens.push_back(tamanho);
    }

    if (_tamanhoItens.size() != static_cast<size_t>(_quantidadeItens))
    {
        cerr << "A quantidade de tamanhos deve ser igual a quantidade de itens." << endl;
        _capacidadeMaxima = 0;
        _quantidadeItens = 0;
        _tamanhoItens.clear();
    }
}

//============================== Métodos ==============================//

//============================= Métodos da classe Leitor_TXT ==============================//