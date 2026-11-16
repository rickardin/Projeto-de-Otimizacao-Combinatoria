#pragma once

#include <string>
#include <vector>

using namespace std;

class Leitor_TXT
{
private:
    int _capacidade;
    vector<int> _valores;
    vector<int> _pesos;

public:
    // ========================= Construtor e Destrutor ========================= //
    Leitor_TXT();
    ~Leitor_TXT();
    // ========================= Construtor e Destrutor ========================= //

    // ========================= Getters ========================= //
    int getCapacidade();
    vector<int> getValores();
    vector<int> getPesos();
    // ========================= Getters ========================= //

    // ========================= Métodos ========================= //
    void lerArquivo(string caminho);
    // ========================= Métodos ========================= //
};
