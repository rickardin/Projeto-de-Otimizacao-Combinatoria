#pragma once

#include <string>

using namespace std;

class Leitor_TXT
{
private:
    int _n;

public:
    Leitor_TXT();
    bool lerArquivo(const string &caminho);
    int getN();
};