#include <iostream>
#include <vector>
#include <random>
#include "PEU.hpp"

using namespace std;

//============================== Recipiente ==============================//

//=============== Construtor ===============//

Recipiente::Recipiente(int cm, int id)
{
    _capacidadeMaxima = cm;
    _capacidadeAtual = 0;
    _id = id;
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

int Recipiente::getId()
{
    return _id;
}

void Recipiente::setId(int id)
{
    _id = id;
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

int Recipiente::getCapacidadeDisponivel()
{
    return _capacidadeMaxima - _capacidadeAtual;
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

PEU::PEU(int quantidadeItens)
{
    _quantidadeRecipientes = 0;
    _quantidadeItens = quantidadeItens;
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

// Algoritmo guloso baseado pelo pseudocódigo da figura 3
// Se tiver uma bagunça o problema está entre o teclado e a cadeira kkkk
void PEU::iniciarPEU(int cm)
{
    vector<int> posicao(_quantidadeItens);
    for (int i = 0; i < _quantidadeItens; i++)
    {
        posicao[i] = i;
    }

    for (int i = 0; i < _quantidadeItens; i++)
    {
        int itemSorteado = rand() % posicao.size();
        int itemAlocando = posicao[itemSorteado];
        posicao.erase(posicao.begin() + itemSorteado);

        bool itemAlocado = false;
        for (int recipienteAtual = 0; recipienteAtual < _quantidadeRecipientes; recipienteAtual++)
        {
            if (_recipientes[recipienteAtual].getCapacidadeAtual() + _itens[itemAlocando].getTamanho() <= cm)
            {
                _recipientes[recipienteAtual].adicionarItem(_itens[itemAlocando]);
                itemAlocado = true;
                break;
            }
        }

        if (!itemAlocado)
        {
            Recipiente novoRecipiente(cm, i);
            novoRecipiente.adicionarItem(_itens[itemAlocando]);
            adicionarRecipiente(novoRecipiente);
        }
    }
}

void PEU::adicionarRecipiente(Recipiente r)
{
    _recipientes.push_back(r);
    _quantidadeRecipientes++;
}

void PEU::adicionarItem(Item i)
{
    _itens.push_back(i);
}

bool PEU::removerRecipiente(int posicao)
{
    if (posicao >= 0 && posicao < _quantidadeRecipientes)
    {
        if (_recipientes[posicao].getCapacidadeAtual() > 0)
        {
            cout << "Não é possível remover o recipiente, pois ele contém itens alocados." << endl;
            return false;
        }
        _recipientes.erase(_recipientes.begin() + posicao);
        _quantidadeRecipientes--;
        return true;
    }
    return false;
}

void PEU::otimizarRecipientes()
{
    bool melhoria = true;

    while (melhoria)
    {
        melhoria = false;

        ordenarRecipientesCrescente(_recipientes, 0, _quantidadeRecipientes - 1);

        for (int i = 0; i < _quantidadeRecipientes - 1; i++)
        {
            Recipiente &recipienteAtual = _recipientes[i];
            for (int j = 0; j < recipienteAtual.getItens().size(); j++)
            {
                Item itemAtual = recipienteAtual.getItens()[j];
                for (int k = i + 1; k < _quantidadeRecipientes; k++)
                {
                    Recipiente &recipienteProximo = _recipientes[k];
                    if (recipienteProximo.getCapacidadeDisponivel() >= itemAtual.getTamanho() && recipienteProximo.getId() != recipienteAtual.getId())
                    {
                        recipienteProximo.adicionarItem(itemAtual);
                        recipienteAtual.removerItem(itemAtual);
                        melhoria = true;
                        break;
                    }
                }
                if (melhoria)
                {
                    break;
                }
            }
            if (recipienteAtual.getItens().empty())
            {
                removerRecipiente(i);
                break;
            }
        }
    }
}

// Mudar para quicksort, pois o insertion sort neste caso quase sempre inicia no pior dos casos
void PEU::ordenarRecipientesCrescente(vector<Recipiente> &recipientes, int inicio, int fim)
{
    if (inicio < fim)
    {
        int pivo = particionar(recipientes, inicio, fim);
        ordenarRecipientesCrescente(recipientes, inicio, pivo - 1);
        ordenarRecipientesCrescente(recipientes, pivo + 1, fim);
    }
}

int PEU::particionar(vector<Recipiente> &recipientes, int inicio, int fim)
{
    int pivo = recipientes[fim].getCapacidadeAtual();
    int i = inicio - 1;

    for (int j = inicio; j < fim; j++)
    {
        if (recipientes[j].getCapacidadeAtual() <= pivo)
        {
            i++;
            swap(recipientes[i], recipientes[j]);
        }
    }
    swap(recipientes[i + 1], recipientes[fim]);

    return i + 1;
}