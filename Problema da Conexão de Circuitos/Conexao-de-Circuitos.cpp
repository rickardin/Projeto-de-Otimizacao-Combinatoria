#include "Conexao-de-Circuitos.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

//============================== Componente ==============================//

//=============== Construtor ===============//

Componente::Componente(double posX, double posY, int conexoesMaximas)
{
    if (conexoesMaximas < 0)
    {
        throw invalid_argument("O limite máximo de conexões não pode ser negativo.");
    }

    _posX = posX;
    _posY = posY;
    _conexoesMaximas = conexoesMaximas;
    _conexoesRestantes = _conexoesMaximas;
}

//=============== Construtor ===============//

//=============== Getters e Setters ===============//

double Componente::getPosX()
{
    return _posX;
}

void Componente::setPosX(double posX)
{
    _posX = posX;
}

double Componente::getPosY()
{
    return _posY;
}

void Componente::setPosY(double posY)
{
    _posY = posY;
}

int Componente::getConexoesMaximas()
{
    return _conexoesMaximas;
}

void Componente::setConexoesMaximas(int conexoesMaximas)
{
    int conexoesRealizadas = _conexoesMaximas - _conexoesRestantes;
    if (conexoesMaximas < conexoesRealizadas)
    {
        cerr << "O limite máximo não pode ser menor que as conexões já realizadas." << endl;
        return;
    }

    _conexoesMaximas = conexoesMaximas;
    _conexoesRestantes = _conexoesMaximas - conexoesRealizadas;
}

int Componente::getConexoesRestantes()
{
    return _conexoesRestantes;
}

void Componente::setConexoesRestantes(int conexoesRestantes)
{
    if (conexoesRestantes < 0 || conexoesRestantes > _conexoesMaximas)
    {
        cerr << "As conexões restantes devem estar entre zero e o limite máximo." << endl;
        return;
    }

    _conexoesRestantes = conexoesRestantes;
}

//=============== Getters e Setters ===============//

//============== Métodos ===============//

bool Componente::conectar(Componente &outroComponente)
{
    if (this == &outroComponente ||
        _conexoesRestantes <= 0 ||
        outroComponente._conexoesRestantes <= 0)
    {
        return false;
    }

    _conexoesRestantes--;
    outroComponente._conexoesRestantes--;
    return true;
}

//============== Métodos ===============//

//============================== Componente ==============================//

//============================== Conexao de Circuitos ==============================//

//=============== Construtor ===============//

Conexao_de_Circuitos::Conexao_de_Circuitos(
    int numeroPontosASeremConectados,
    int numeroTotalDeConexoes)
{
    if (numeroPontosASeremConectados < 0 || numeroTotalDeConexoes < 0)
    {
        throw invalid_argument("A quantidade de pontos e conexões não pode ser negativa.");
    }

    _numeroPontosASeremConectados = numeroPontosASeremConectados;
    _numeroTotalDeConexoes = numeroTotalDeConexoes;
}

//============== Construtor ===============//

//=============== Getters e Setters ===============//

int Conexao_de_Circuitos::getNumeroPontosASeremConectados()
{
    return _numeroPontosASeremConectados;
}

void Conexao_de_Circuitos::setNumeroPontosASeremConectados(
    int numeroPontosASeremConectados)
{
    if (numeroPontosASeremConectados < 0 ||
        numeroPontosASeremConectados < static_cast<int>(_componentes.size()))
    {
        cerr << "O número de pontos não pode ser menor que a quantidade de componentes adicionados." << endl;
        return;
    }

    _numeroPontosASeremConectados = numeroPontosASeremConectados;
}

int Conexao_de_Circuitos::getNumeroTotalDeConexoes()
{
    return _numeroTotalDeConexoes;
}

void Conexao_de_Circuitos::setNumeroTotalDeConexoes(int numeroTotalDeConexoes)
{
    if (numeroTotalDeConexoes < 0 ||
        numeroTotalDeConexoes < static_cast<int>(_conexoes.size()))
    {
        cerr << "O total de conexões não pode ser menor que a quantidade já realizada." << endl;
        return;
    }

    _numeroTotalDeConexoes = numeroTotalDeConexoes;
}

vector<Componente> Conexao_de_Circuitos::getComponentes()
{
    return _componentes;
}

void Conexao_de_Circuitos::setComponentes(vector<Componente> componentes)
{
    if (componentes.size() > static_cast<size_t>(_numeroPontosASeremConectados))
    {
        cerr << "A quantidade de componentes excede o número de pontos informado." << endl;
        return;
    }

    _componentes = componentes;
    _conexoes.clear();
}

vector<pair<int, int>> Conexao_de_Circuitos::getConexoes()
{
    return _conexoes;
}

//=============== Getters e Setters ===============//

//=============== Métodos ===============//

void Conexao_de_Circuitos::adicionarComponente(Componente componente)
{
    if (_componentes.size() >= static_cast<size_t>(_numeroPontosASeremConectados))
    {
        cerr << "Não é possível adicionar mais componentes que o número de pontos informado." << endl;
        return;
    }

    _componentes.push_back(componente);
}

bool Conexao_de_Circuitos::conectarComponentes(
    int idComponente1,
    int idComponente2)
{
    if (idComponente1 < 0 || idComponente2 < 0 ||
        idComponente1 >= static_cast<int>(_componentes.size()) ||
        idComponente2 >= static_cast<int>(_componentes.size()) ||
        idComponente1 == idComponente2 ||
        static_cast<int>(_conexoes.size()) >= _numeroTotalDeConexoes)
    {
        return false;
    }

    for (size_t i = 0; i < _conexoes.size(); i++)
    {
        if ((_conexoes[i].first == idComponente1 &&
             _conexoes[i].second == idComponente2) ||
            (_conexoes[i].first == idComponente2 &&
             _conexoes[i].second == idComponente1))
        {
            return false;
        }
    }

    if (!_componentes[idComponente1].conectar(_componentes[idComponente2]))
    {
        return false;
    }

    _conexoes.push_back(make_pair(idComponente1, idComponente2));
    return true;
}

bool Conexao_de_Circuitos::otimizarConexoes()
{
    struct Aresta
    {
        int componente1;
        int componente2;
        double distancia;
    };

    int quantidadeComponentes = static_cast<int>(_componentes.size());
    int quantidadeConexoes = _numeroTotalDeConexoes;

    if (quantidadeComponentes != _numeroPontosASeremConectados)
    {
        cerr << "A quantidade de componentes não corresponde ao número de pontos informado." << endl;
        return false;
    }

    if (quantidadeComponentes == 0)
    {
        return quantidadeConexoes == 0;
    }

    if (quantidadeComponentes < 2 ||
        quantidadeConexoes < (quantidadeComponentes + 1) / 2)
    {
        cerr << "Não há conexões suficientes para conectar cada componente ao menos uma vez." << endl;
        return false;
    }

    vector<int> limites(quantidadeComponentes);
    long long somaLimites = 0;
    for (int i = 0; i < quantidadeComponentes; i++)
    {
        limites[i] = _componentes[i].getConexoesMaximas();
        if (limites[i] < 1 ||
            !isfinite(_componentes[i].getPosX()) ||
            !isfinite(_componentes[i].getPosY()))
        {
            cerr << "Cada componente precisa ter grau máximo positivo e coordenadas finitas." << endl;
            return false;
        }
        somaLimites += limites[i];
    }

    long long quantidadeMaximaArestas =
        static_cast<long long>(quantidadeComponentes) *
        (quantidadeComponentes - 1) / 2;
    if (quantidadeConexoes > quantidadeMaximaArestas ||
        2LL * quantidadeConexoes > somaLimites)
    {
        cerr << "O total solicitado excede os limites de conexões dos componentes." << endl;
        return false;
    }

    vector<Aresta> arestas;
    arestas.reserve(static_cast<size_t>(quantidadeMaximaArestas));
    for (int i = 0; i < quantidadeComponentes; i++)
    {
        for (int j = i + 1; j < quantidadeComponentes; j++)
        {
            double distancia = hypot(
                _componentes[i].getPosX() - _componentes[j].getPosX(),
                _componentes[i].getPosY() - _componentes[j].getPosY());
            if (!isfinite(distancia))
            {
                cerr << "A distância entre dois componentes excede o intervalo numérico suportado." << endl;
                return false;
            }
            arestas.push_back({i, j, distancia});
        }
    }

    sort(arestas.begin(), arestas.end(),
         [](const Aresta &a, const Aresta &b)
         {
             return a.distancia < b.distancia;
         });

    vector<int> graus(quantidadeComponentes, 0);
    vector<bool> selecionadas(arestas.size(), false);
    int conexoesSelecionadas = 0;

    // Primeiro cobre todos os componentes, usando pares de vértices ainda isolados.
    for (size_t i = 0; i < arestas.size(); i++)
    {
        int componente1 = arestas[i].componente1;
        int componente2 = arestas[i].componente2;
        if (graus[componente1] == 0 && graus[componente2] == 0 &&
            graus[componente1] < limites[componente1] &&
            graus[componente2] < limites[componente2])
        {
            selecionadas[i] = true;
            graus[componente1]++;
            graus[componente2]++;
            conexoesSelecionadas++;
        }
    }

    for (int componente = 0; componente < quantidadeComponentes; componente++)
    {
        if (graus[componente] == 0)
        {
            bool conectado = false;
            for (size_t i = 0; i < arestas.size(); i++)
            {
                int outroComponente = -1;
                if (arestas[i].componente1 == componente)
                {
                    outroComponente = arestas[i].componente2;
                }
                else if (arestas[i].componente2 == componente)
                {
                    outroComponente = arestas[i].componente1;
                }

                if (outroComponente != -1 &&
                    graus[outroComponente] < limites[outroComponente])
                {
                    selecionadas[i] = true;
                    graus[componente]++;
                    graus[outroComponente]++;
                    conexoesSelecionadas++;
                    conectado = true;
                    break;
                }
            }

            if (!conectado)
            {
                cerr << "Não foi possível satisfazer o grau mínimo de todos os componentes." << endl;
                return false;
            }
        }
    }

    for (size_t i = 0; i < arestas.size() &&
                       conexoesSelecionadas < quantidadeConexoes;
         i++)
    {
        int componente1 = arestas[i].componente1;
        int componente2 = arestas[i].componente2;
        if (!selecionadas[i] &&
            graus[componente1] < limites[componente1] &&
            graus[componente2] < limites[componente2])
        {
            selecionadas[i] = true;
            graus[componente1]++;
            graus[componente2]++;
            conexoesSelecionadas++;
        }
    }

    if (conexoesSelecionadas != quantidadeConexoes)
    {
        cerr << "Não foi possível construir uma solução com a quantidade de conexões solicitada." << endl;
        return false;
    }

    // Trocas locais reduzem o comprimento sem violar os limites de grau.
    bool melhoria = true;
    while (melhoria)
    {
        melhoria = false;
        for (size_t i = 0; i < arestas.size() && !melhoria; i++)
        {
            if (selecionadas[i])
            {
                continue;
            }

            for (int j = static_cast<int>(arestas.size()) - 1; j >= 0; j--)
            {
                if (!selecionadas[j] ||
                    arestas[i].distancia >= arestas[j].distancia)
                {
                    continue;
                }

                int removidos[2] = {
                    arestas[j].componente1,
                    arestas[j].componente2};
                int adicionados[2] = {
                    arestas[i].componente1,
                    arestas[i].componente2};
                bool grausValidos = true;

                for (int k = 0; k < 4; k++)
                {
                    int componente = k < 2 ? removidos[k] : adicionados[k - 2];
                    bool jaVerificado = false;
                    for (int l = 0; l < k; l++)
                    {
                        int componenteVerificado =
                            l < 2 ? removidos[l] : adicionados[l - 2];
                        if (componenteVerificado == componente)
                        {
                            jaVerificado = true;
                            break;
                        }
                    }

                    if (jaVerificado)
                    {
                        continue;
                    }

                    int novoGrau = graus[componente];
                    if (componente == removidos[0] ||
                        componente == removidos[1])
                    {
                        novoGrau--;
                    }
                    if (componente == adicionados[0] ||
                        componente == adicionados[1])
                    {
                        novoGrau++;
                    }

                    if (novoGrau < 1 || novoGrau > limites[componente])
                    {
                        grausValidos = false;
                        break;
                    }
                }

                if (!grausValidos)
                {
                    continue;
                }

                selecionadas[j] = false;
                graus[arestas[j].componente1]--;
                graus[arestas[j].componente2]--;
                selecionadas[i] = true;
                graus[arestas[i].componente1]++;
                graus[arestas[i].componente2]++;
                melhoria = true;
                break;
            }
        }
    }

    _conexoes.clear();
    for (int i = 0; i < quantidadeComponentes; i++)
    {
        _componentes[i].setConexoesRestantes(limites[i]);
    }

    for (size_t i = 0; i < arestas.size(); i++)
    {
        if (selecionadas[i] &&
            !conectarComponentes(arestas[i].componente1, arestas[i].componente2))
        {
            _conexoes.clear();
            for (int j = 0; j < quantidadeComponentes; j++)
            {
                _componentes[j].setConexoesRestantes(limites[j]);
            }
            cerr << "Falha ao registrar uma conexão da solução otimizada." << endl;
            return false;
        }
    }

    return true;
}

//============== Métodos ===============//

//============================== Conexao de Circuitos ==============================//