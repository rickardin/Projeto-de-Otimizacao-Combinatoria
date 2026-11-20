#pragma once

#include <string>
#include <vector>

using namespace std;

class Leitor_TXT
{
private:
    int _capacidadeMaxima;
    int _quantidadeItens;
    vector<int> _tamanhoItens;

public:
    // ========================= Construtor e Destrutor ========================= //
    Leitor_TXT();
    ~Leitor_TXT();
    // ========================= Construtor e Destrutor ========================= //

    // ========================= Getters ========================= //
    int getCapacidadeMaxima();
    int getQuantidadeItens();
    vector<int> getTamanhoItens();
    // ========================= Getters ========================= //

    // ========================= Métodos ========================= //
    void lerArquivo(string c);
    // ========================= Métodos ========================= //
};
