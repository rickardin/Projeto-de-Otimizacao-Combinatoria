#pragma once

#include <string>
#include <vector>

using namespace std;

class Mochila;

class Criar_CSV
{
private:
    string _caminho;

public:
    // ========================= Construtor e Destrutor ========================= //
    Criar_CSV();
    ~Criar_CSV();
    // ========================= Construtor e Destrutor ========================= //

    // ========================= Métodos ========================= //
    void criarArquivo(string caminho);
    void adicionarIteracao(int iteracao, Mochila &mochila);
    void finalizarArquivo(int iteracoes, Mochila &mochila);
    // ========================= Métodos ========================= //
};