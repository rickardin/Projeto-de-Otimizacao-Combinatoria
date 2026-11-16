#pragma once

#include <vector>

using namespace std;

class Elemento_Tabu
{
private:
    int _numeroElemento;
    int _rodadasRestantes;

public:
    Elemento_Tabu(int n, int r);

    int getRodadasRestantes();
    int getNumeroElemento();
    
    void decrementarRodadas();
};

class Item
{
private:
    int _peso;
    int _valor;

public:
    Item(int p, int v);

    int getValor();
    void setValor(int v);

    int getPeso();
    void setPeso(int p);
};

class Mochila
{
private:
    int _capacidade;
    int _pesoAtual;
    int _valorAtual;
    int _rodadasTabu;
    vector<bool> _solucaoAtual;
    vector<bool> _solucaoMelhor;
    vector<Elemento_Tabu> _elementosTabu;
    vector<Item> _itens;

public:
    // ========================= Construtor e Destrutor ========================= //
    Mochila(int c, int t);
    ~Mochila();
    // ========================= Construtor e Destrutor ========================= //

    // ========================= Getters e Setters ========================= //
    int getCapacidade();
    void setCapacidade(int c);

    int getPesoAtual();
    void setPesoAtual(int p);

    int getValorAtual();
    void setValorAtual(int v);

    int getRodadasTabu();
    void setRodadasTabu(int r);

    vector<Item> getItens();
    void setItens(vector<Item> i);

    vector<Elemento_Tabu> getElementosTabu();
    void setElementosTabu(vector<Elemento_Tabu> e);

    vector<bool> getSolucaoAtual();
    void setSolucaoAtual(vector<bool> s);

    vector<bool> getSolucaoMelhor();
    int getSolucaoMelhorPeso();
    int getSolucaoMelhorValor();
    void setMelhorSolucao(vector<bool> s);
    // ========================= Getters e Setters ========================= //
    
    // ================================= Métodos ================================== //
    void alterarItem(int posicao, vector<bool> proximaSolucao);
    
    int calcularPeso(vector<bool> solucaoAtual);
    int calcularValor(vector<bool> solucaoAtual);
    
    void adicionarElementoTabu(Elemento_Tabu e);
    void removerElementoTabu(Elemento_Tabu e);

    vector<bool> gerarSolucaoInicial();
    vector<bool> avaliarSolucoes(vector<bool> solucaoAtual);

    bool compararSolucoes(vector<bool> solucaoAtual, vector<bool> solucaoMelhor);
    // ================================== Métodos ================================== //

    // ========================= Métodos de Impressão ========================= //
    void imprimirListaItens();
    void imprimirSolucaoAtual();
    void imprimirSolucaoMelhor();
    void imprimirElementosTabu();
    // ========================= Métodos de Impressão ========================= //
};