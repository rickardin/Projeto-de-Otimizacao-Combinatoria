#include "Criar CSV.hpp"
#include "Mochila-Binaria.hpp"
#include <iostream>
#include <fstream>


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

void Criar_CSV::adicionarIteracao(int it, Mochila &mo)
{
    ofstream arquivo(_caminho, ios::app);

    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel abrir o arquivo CSV." << endl;
        return;
    }

    vector<bool> solucaoAtual = mo.getSolucaoAtual();
    int peso = mo.getPesoAtual();
    int valor = mo.getValorAtual();

    arquivo << "\"" << it << ".\", \"";
    for (int i = 0; i < solucaoAtual.size(); i++)
    {
        arquivo << solucaoAtual[i];
    }
    arquivo << "\", \"P-" << peso << "\", \"V-" << valor << "\"" << endl;
}

void Criar_CSV::finalizarArquivo(int it, Mochila &mo)
{
    ofstream arquivo(_caminho, ios::app);

    if (!arquivo.is_open())
    {
        cerr << "Nao foi possivel abrir o arquivo CSV." << endl;
        return;
    }

    vector<bool> melhorSolucao = mo.getSolucaoMelhor();
    vector<bool> solucaoAtual = mo.getSolucaoAtual();
    int melhorPeso = mo.getSolucaoMelhorPeso();
    int melhorValor = mo.getSolucaoMelhorValor();
    int pesoAtual = mo.getPesoAtual();
    int valorAtual = mo.getValorAtual();

    arquivo << ",,,," << endl;
    arquivo << "\"Número de iterações\", " << it << ", ,," << endl;

    arquivo << "\"Melhor Solução\", \"";
    for (int i = 0; i < melhorSolucao.size(); i++)
    {
        arquivo << melhorSolucao[i];
    }
    arquivo << "\", \"P-" << melhorPeso << "\", \"V-" << melhorValor << "\"" << endl;

    arquivo << "\"Solução Atual\", \"";
    for (int i = 0; i < solucaoAtual.size(); i++)
    {
        arquivo << solucaoAtual[i];
    }
    arquivo << "\", \"P-" << pesoAtual << "\", \"V-" << valorAtual << "\"" << endl;
}

//============================== Métodos da classe Criar_CSV ==============================//