#pragma once

#include <string>
#include <vector>

using namespace std;

class Leitor_TXT
{
private:
    int _numeroPontosASeremConectados;
    int _numeroTotalDeConexoes;
    int _conexoesMaximasPorComponente;
    vector<double> _posicoesX;
    vector<double> _posicoesY;

public:
    // ========================= Construtor e Destrutor ========================= //
    Leitor_TXT();
    ~Leitor_TXT();
    // ========================= Construtor e Destrutor ========================= //

    // ========================= Getters ========================= //
    int getNumeroPontosASeremConectados();
    int getNumeroTotalDeConexoes();
    int getConexoesMaximasPorComponente();
    vector<double> getPosicoesX();
    vector<double> getPosicoesY();
    // ========================= Getters ========================= //

    // ========================= Métodos ========================= //
    bool lerArquivo(string c);
    // ========================= Métodos ========================= //
};