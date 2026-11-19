#include <iostream>
#include <vector>
#include "PEU.hpp"

using namespace std;

//============================== Recipiente ==============================//

//=============== Construtor ===============//

Recipiente::Recipiente(int cm)
{
    _capacidadeMaxima = cm;
    _capacidadeAtual = 0;
}

//=============== Construtor ===============//

//=============== Getters e Setters ===============//

vector<Item> Recipiente::getItens()
{
    return _itensAlocados;
}

void Recipiente::setItens(vector<Item> itensAlocados)
{
    _itensAlocados = itensAlocados;
}

int Recipiente::getCapacidadeAtual()
{
    return _capacidadeAtual;
}

void Recipiente::setCapacidadeAtual(int capacidadeAtual)
{
    _capacidadeAtual = capacidadeAtual;
}

int Recipiente::getCapacidadeMaxima()
{
    return _capacidadeMaxima;
}

void Recipiente::setCapacidadeMaxima(int capacidadeMaxima)
{
    _capacidadeMaxima = capacidadeMaxima;
}

//=============== Getters e Setters ===============//

//=============== Métodos ===============//

void Recipiente::adicionarItem(Item i)
{
    _itensAlocados.push_back(i);
    _capacidadeAtual += i.getTamanho();
}

bool Recipiente::removerItem(Item i)
{
    for (auto it = _itensAlocados.begin(); it != _itensAlocados.end(); ++it)
    {
        if (it->getTamanho() == i.getTamanho())
        {
            _capacidadeAtual -= it->getTamanho();
            _itensAlocados.erase(it);
            return true;
        }
    }
    return false;
}

//=============== Métodos ===============//

//============================== Recipiente ==============================//

//============================== Item ==============================//

//=============== Construtor ===============//

Item::Item(int t)
{
    _tamanho = t;
}

//=============== Construtor ===============//

//=============== Getter ===============//

int Item::getTamanho()
{
    return _tamanho;
}

//=============== Getter ===============//

//============================== Item ==============================//

//============================== PEU ==============================//

//=============== Construtor ===============//

PEU::PEU()
{
    _quantidadeRecipientes = 0;
    _quantidadeItens = 0;
}

//=============== Construtor ===============//

//=============== Getters e Setters ===============//

vector<Recipiente> PEU::getRecipientes()
{
    return _recipientes;
}

void PEU::setRecipientes(vector<Recipiente> recipientes)
{
    _recipientes = recipientes;
}

vector<Item> PEU::getItens()
{
    return _itens;
}

void PEU::setItens(vector<Item> itens)
{
    _itens = itens;
}

int PEU::getQuantidadeRecipientes()
{
    return _quantidadeRecipientes;
}

void PEU::setQuantidadeRecipientes(int quantidadeRecipientes)
{
    _quantidadeRecipientes = quantidadeRecipientes;
}

int PEU::getQuantidadeItens()
{
    return _quantidadeItens;
}

void PEU::setQuantidadeItens(int quantidadeItens)
{
    _quantidadeItens = quantidadeItens;
}

//=============== Getters e Setters ===============//

//=============== Métodos ===============//

void PEU::adicionarRecipiente(Recipiente r)
{

}

void PEU::adicionarItem(Item i)
{

}

bool PEU::removerItem(int i)
{
    return false;
}

bool PEU::removerRecipiente(int i)
{
    return false;
}

void PEU::preencherRecipientes()
{

}