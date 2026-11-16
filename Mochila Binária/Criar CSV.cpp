#include "Criar CSV.hpp"
#include "Mochila-Binaria.hpp"
#include <fstream>
#include <stdexcept>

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

void Criar_CSV::criarArquivo(string caminho)
{
    ofstream arquivo(caminho);

    if (!arquivo.is_open())
    {
        throw runtime_error("Nao foi possivel criar o arquivo: " + caminho);
    }

    _caminho = caminho;
}

void Criar_CSV::adicionarIteracao(int iteracao, Mochila &mochila)
{
    ofstream arquivo(_caminho, ios::app);

    if (!arquivo.is_open())
    {
        throw runtime_error("Nao foi possivel abrir o arquivo CSV.");
    }

    vector<bool> solucaoAtual = mochila.getSolucaoAtual();
    int peso = mochila.getPesoAtual();
    int valor = mochila.getValorAtual();

    arquivo << "\"" << iteracao << ".\", \"";
    for (int i = 0; i < solucaoAtual.size(); i++)
    {
        arquivo << solucaoAtual[i];
    }
    arquivo << "\", \"P-" << peso << "\", \"V-" << valor << "\"" << endl;
}

void Criar_CSV::finalizarArquivo(int iteracoes, Mochila &mochila)
{
    ofstream arquivo(_caminho, ios::app);

    if (!arquivo.is_open())
    {
        throw runtime_error("Nao foi possivel abrir o arquivo CSV.");
    }

    vector<bool> melhorSolucao = mochila.getSolucaoMelhor();
    vector<bool> solucaoAtual = mochila.getSolucaoAtual();
    int melhorPeso = mochila.getSolucaoMelhorPeso();
    int melhorValor = mochila.getSolucaoMelhorValor();
    int pesoAtual = mochila.getPesoAtual();
    int valorAtual = mochila.getValorAtual();

    arquivo << ",,,," << endl;
    arquivo << "\"Número de iterações\", " << iteracoes << ", ,," << endl;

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