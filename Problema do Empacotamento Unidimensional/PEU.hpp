#pragma once

#include <vector>

using namespace std;

class Recipiente
{
private:
    vector<Item> _itensAlocados;
    int _capacidadeMaxima;
    int _capacidadeAtual;

public:
    // ============ Construtor ============ //
    Recipiente(int cm);
    // ============ Construtor ============ //

    // ============ Getters e Setters ============ //
    vector<Item> getItens();
    void setItens(vector<Item> itensAlocados);

    int getCapacidadeAtual();
    void setCapacidadeAtual(int capacidadeAtual);

    int getCapacidadeMaxima();
    void setCapacidadeMaxima(int capacidadeMaxima);
    // ============ Getters e Setters ============ //

    // ============ Métodos ============ //
    void adicionarItem(Item i);
    bool removerItem(Item i);
    int getCapacidadeDisponivel();
    // ============ Métodos ============ //
};

class Item
{
private:
    int _tamanho;
public:
    // ============ Construtor ============ //
    Item(int t);
    // ============ Construtor ============ //

    // ============ Getter ============ //
    int getTamanho();
    // ============ Getter ============ //
};

class PEU
{
private:
    vector<Recipiente> _recipientes;
    vector<Item> _itens;
    int _quantidadeRecipientes;
    int _quantidadeItens;
public:
    // ============ Construtor ============ //
    PEU();
    // ============ Construtor ============ //

    // ============ Getters e Setters ============ //
    vector<Recipiente> getRecipientes();
    void setRecipientes(vector<Recipiente> recipientes);

    vector<Item> getItens();
    void setItens(vector<Item> itens);

    int getQuantidadeRecipientes();
    void setQuantidadeRecipientes(int quantidadeRecipientes);

    int getQuantidadeItens();
    void setQuantidadeItens(int quantidadeItens);
    // ============ Getters e Setters ============ //

    // ============ Métodos ============ //
    void adicionarRecipiente(Recipiente r);
    void adicionarItem(Item i);
    bool removerItem(int i);
    bool removerRecipiente(int i);
    void preencherRecipientes();
    // ============ Métodos ============ //
};