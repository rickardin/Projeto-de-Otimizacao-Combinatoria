#include "Criar CSV.hpp"
#include "PEU.hpp"
#include <fstream>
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

void Criar_CSV::criarArquivo(string c)
{
    ofstream arquivo(c);

    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel criar o arquivo: " + c << endl;
        return;
    }

    _caminho = c;
}

void Criar_CSV::finalizarArquivo(PEU &peu)
{
    ofstream arquivo(_caminho, ios::app);

    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel abrir o arquivo CSV." << endl;
        return;
    }

    vector<Recipiente> recipientes = peu.getRecipientes();
    arquivo << "Recipiente, Itens alocados (pesos apenas), Capacidade Atual/Capacidade Maxima" << endl;

    int capacidadeNaoAlocada = 0;
    for (Recipiente recipiente : recipientes)
    {
        arquivo << "\"" << recipiente.getId() << ".\", \"";
        vector<Item> itens = recipiente.getItens();
        for (size_t i = 0; i < itens.size(); ++i)
        {
            if (i > 0)
            {
                arquivo << ", ";
            }
            arquivo << itens[i].getTamanho();
        }
        arquivo << "\", \"" << recipiente.getCapacidadeAtual()
                << "/" << recipiente.getCapacidadeMaxima() << "\"" << endl;
        capacidadeNaoAlocada += recipiente.getCapacidadeDisponivel();
    }

    arquivo << ",,," << endl;
    arquivo << "Número de recipientes:, " << recipientes.size() << endl;
    arquivo << "Capacidade não alocada:, " << capacidadeNaoAlocada << endl;
}

//============================== Métodos da classe Criar_CSV ==============================//