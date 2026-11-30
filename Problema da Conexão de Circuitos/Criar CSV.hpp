#pragma once

#include <string>

using namespace std;

class Conexao_de_Circuitos;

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
    bool criarArquivo(string c);
    bool finalizarArquivo(Conexao_de_Circuitos &conexao);
    // ========================= Métodos ========================= //
};