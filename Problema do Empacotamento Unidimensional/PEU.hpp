#pragma once

#include <vector>

using namespace std;

class Item;

class Recipiente
{
private:
    vector<Item> _itensAlocados;
    int _capacidadeMaxima;
    int _capacidadeAtual;
    int _id;

public:
    // ============ Construtor ============ //
    Recipiente(int cm, int id);
    // ============ Construtor ============ //

    // ============ Getters e Setters ============ //
    vector<Item> getItens();
    void setItens(vector<Item> itensAlocados);

    int getCapacidadeAtual();
    void setCapacidadeAtual(int capacidadeAtual);

    int getCapacidadeMaxima();
    void setCapacidadeMaxima(int capacidadeMaxima);

    int getId();
    void setId(int id);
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
    PEU(int quantidadeItens);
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
    void iniciarPEU(int cm);
    void adicionarRecipiente(Recipiente r);
    void adicionarItem(Item i);
    bool removerRecipiente(int i);
    void otimizarRecipientes();
    void ordenarRecipientesCrescente(vector<Recipiente>& recipientes, int inicio, int fim);
    int particionar(vector<Recipiente>& recipientes, int inicio, int fim);
    // ============ Métodos ============ //
};