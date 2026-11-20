#pragma once

#include <string>

class PEU;

class Criar_CSV
{
private:
    std::string _caminho;

public:
    // ========================= Construtor e Destrutor ========================= //
    Criar_CSV();
    ~Criar_CSV();
    // ========================= Construtor e Destrutor ========================= //

    // ========================= Métodos ========================= //
    void criarArquivo(std::string c);
    void finalizarArquivo(PEU &peu);
    // ========================= Métodos ========================= //
};
