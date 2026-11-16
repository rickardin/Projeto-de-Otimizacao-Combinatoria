#include "Mochila-Binaria.hpp"
#include <iostream>

using namespace std;

//============================== Métodos da classe Elemento_Tabu ==============================//

Elemento_Tabu::Elemento_Tabu(int n, int r)
{
    _numeroElemento = n;
    _rodadasRestantes = r;
}

int Elemento_Tabu::getRodadasRestantes()
{
    return _rodadasRestantes;
}

int Elemento_Tabu::getNumeroElemento()
{
    return _numeroElemento;
}

/**
 * Decrementa o número de rodadas e avalia se o elemento é maior que 0
 * se for maior que 0, o elemento ainda é tabu, caso contrário, ele deixa de ser tabu
 * e é removido da lista de elementos tabu
 */
void Elemento_Tabu::decrementarRodadas()
{
    _rodadasRestantes--;
}

//============================== Métodos da classe Elemento_Tabu ==============================//

//============================== Métodos da classe Item ==============================//

Item::Item(int p, int v)
{
    _peso = p;
    _valor = v;
}

int Item::getValor()
{
    return _valor;
}

void Item::setValor(int v)
{
    _valor = v;
}

int Item::getPeso()
{
    return _peso;
}

void Item::setPeso(int p)
{
    _peso = p;
}

//============================== Métodos da classe Item ==============================//

//============================== Métodos da classe Mochila ==============================//

//============================== Construtor e Destrutor ==============================//

Mochila::Mochila(int c, int t)
{
    _capacidade = c;
    _pesoAtual = 0;
    _valorAtual = 0;
    _rodadasTabu = t;
}

Mochila::~Mochila()
{
    _solucaoAtual.clear();
    _solucaoMelhor.clear();
    _elementosTabu.clear();
    _itens.clear();
}

//============================== Construtor e Destrutor ==============================//

//============================== Getters e Setters ==============================//

int Mochila::getCapacidade()
{
    return _capacidade;
}

void Mochila::setCapacidade(int c)
{
    _capacidade = c;
}

int Mochila::getPesoAtual()
{
    return _pesoAtual;
}

void Mochila::setPesoAtual(int p)
{
    _pesoAtual = p;
}

int Mochila::getValorAtual()
{
    return _valorAtual;
}

void Mochila::setValorAtual(int v)
{
    _valorAtual = v;
}

int Mochila::getRodadasTabu()
{
    return _rodadasTabu;
}

void Mochila::setRodadasTabu(int r)
{
    _rodadasTabu = r;
}

vector<Item> Mochila::getItens()
{
    return _itens;
}

void Mochila::setItens(vector<Item> i)
{
    _itens = i;
}

vector<Elemento_Tabu> Mochila::getElementosTabu()
{
    return _elementosTabu;
}

void Mochila::setElementosTabu(vector<Elemento_Tabu> e)
{
    _elementosTabu = e;
}

vector<bool> Mochila::getSolucaoAtual()
{
    return _solucaoAtual;
}

void Mochila::setSolucaoAtual(vector<bool> s)
{
    _solucaoAtual = s;
}

vector<bool> Mochila::getSolucaoMelhor()
{
    return _solucaoMelhor;
}

int Mochila::getSolucaoMelhorPeso()
{
    return calcularPeso(_solucaoMelhor);
}

int Mochila::getSolucaoMelhorValor()
{
    return calcularValor(_solucaoMelhor);
}

void Mochila::setMelhorSolucao(vector<bool> s)
{
    _solucaoMelhor = s;
}

//============================== Getters e Setters ==============================//

//============================== Métodos ==============================//

void Mochila::alterarItem(int posicao, vector<bool> proximaSolucao)
{
    try
    {
        proximaSolucao[posicao] = !_solucaoAtual[posicao];
        _solucaoAtual = proximaSolucao;

        // Atualiza o peso e valor atual da mochila
        _pesoAtual = calcularPeso(_solucaoAtual);
        _valorAtual = calcularValor(_solucaoAtual);

        // Adiciona o item alterado à lista de elementos tabu
        Elemento_Tabu elementoTabu(posicao, _rodadasTabu);

        adicionarElementoTabu(elementoTabu);
    }
    catch (const out_of_range &e)
    {
        cerr << "\033[31mErro: Posição inválida na solução atual.\033[0m " << e.what() << endl;
    }
    catch (const bad_alloc &e)
    {
        cerr << "\033[31mErro: Falha na alocação de memória.\033[0m " << e.what() << endl;
    }
    catch (const exception &e)
    {
        cerr << "\033[31mErro: Exceção não tratada.\033[0m " << e.what() << endl;
    }
}

int Mochila::calcularPeso(vector<bool> solucaoAtual)
{
    int peso = 0;
    for (int i = 0; i < solucaoAtual.size(); i++)
    {
        if (solucaoAtual[i])
        {
            peso += _itens[i].getPeso();
        }
    }
    return peso;
}

int Mochila::calcularValor(vector<bool> solucaoAtual)
{
    int valor = 0;
    for (int i = 0; i < solucaoAtual.size(); i++)
    {
        if (solucaoAtual[i])
        {
            valor += _itens[i].getValor();
        }
    }
    return valor;
}

void Mochila::adicionarElementoTabu(Elemento_Tabu e)
{
    _elementosTabu.push_back(e);
}

void Mochila::removerElementoTabu(Elemento_Tabu e)
{
    if (e.getRodadasRestantes() <= 0)
    {
        for (auto it = _elementosTabu.begin(); it != _elementosTabu.end(); ++it)
        {
            if (it->getNumeroElemento() == e.getNumeroElemento())
            {
                _elementosTabu.erase(it);
                return;
            }
        }
    }
}

vector<bool> Mochila::gerarSolucaoInicial()
{
    vector<bool> solucaoInicial(_itens.size(), false);
    return solucaoInicial;
}

vector<bool> Mochila::avaliarSolucoes(vector<bool> solucaoAtual)
{
    // Lista as opções disponíveis para a solução atual
    vector<bool> proximaSolucao = solucaoAtual;
    vector<bool> solucoesDisponiveis;

    // Avalia as soluções disponíveis, considerando os elementos tabu e a capacidade da mochila
    solucoesDisponiveis.resize(_itens.size(), false);
    for (int i = 0; i < _itens.size(); i++)
    {
        bool elementoTabu = false;
        for (int j = 0; j < _elementosTabu.size(); j++)
        {
            if (_elementosTabu[j].getNumeroElemento() == i &&
                _elementosTabu[j].getRodadasRestantes() > 0)
            {
                elementoTabu = true;
                break;
            }
        }

        proximaSolucao[i] = !proximaSolucao[i];
        if (!elementoTabu && calcularPeso(proximaSolucao) <= _capacidade)
        {
            solucoesDisponiveis[i] = true;
        }
        else
        {
            solucoesDisponiveis[i] = false;
        }
        proximaSolucao[i] = !proximaSolucao[i];
    }

    // Avalia a melhor solução disponível com base no custo-benefício (valor/peso)
    double melhorCustoBeneficio = 0.0;
    int melhorPosicao = 0;
    for (int i = 0; i < proximaSolucao.size(); i++)
    {
        if (solucoesDisponiveis[i])
        {
            double custoBeneficio = (double)_itens[i].getValor() / _itens[i].getPeso();
            if (custoBeneficio > melhorCustoBeneficio)
            {
                melhorCustoBeneficio = custoBeneficio;
                melhorPosicao = i;
            }
        }
    }
    alterarItem(melhorPosicao, proximaSolucao);

    if (compararSolucoes(_solucaoAtual, _solucaoMelhor))
    {
        _solucaoMelhor = _solucaoAtual;
    }

    return _solucaoAtual;
}

bool Mochila::compararSolucoes(vector<bool> solucaoAtual, vector<bool> solucaoMelhor)
{
    int valorAtual = calcularValor(solucaoAtual);
    int valorMelhor = calcularValor(solucaoMelhor);

    return valorAtual >= valorMelhor;
}

//============================== Métodos ==============================//

//============================== Métodos de Impressão ==============================//

void Mochila::imprimirListaItens()
{
    cout << "\033[1;34mLista de Itens:\033[0m" << endl;
    for (int i = 0; i < _itens.size(); i++)
    {
        cout << "Item " << i + 1 << ": Peso = " << _itens[i].getPeso() << ", Valor = " << _itens[i].getValor() << endl;
    }
}

void Mochila::imprimirSolucaoAtual()
{
    cout << "\033[1;34mSolução Atual:\033[0m" << endl;
    for (int i = 0; i < _solucaoAtual.size(); i++)
    {
        cout << "Item " << i + 1 << ": " << (_solucaoAtual[i] ? "Selecionado" : "Não Selecionado") << endl;
    }
}

void Mochila::imprimirSolucaoMelhor()
{
    cout << "\033[1;34mMelhor Solução Encontrada:\033[0m" << endl;
    for (int i = 0; i < _solucaoMelhor.size(); i++)
    {
        cout << "Item " << i + 1 << ": " << (_solucaoMelhor[i] ? "Selecionado" : "Não Selecionado") << endl;
    }
}

void Mochila::imprimirElementosTabu()
{
    cout << "\033[1;34mElementos Tabu:\033[0m" << endl;
    for (int i = 0; i < _elementosTabu.size(); i++)
    {
        cout << "Elemento Tabu " << i + 1 << ": Número do Elemento = " 
             << _elementosTabu[i].getNumeroElemento() << ", Rodadas Restantes = " 
             << _elementosTabu[i].getRodadasRestantes() << endl;
    }
}

//============================== Métodos de Impressão ==============================//

//============================== Métodos da classe Mochila ==============================//