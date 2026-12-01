#pragma once

#include "Designacao-Generalizada.hpp"

#include <string>

using namespace std;

class Leitor_TXT
{
private:
    GAP _problema;

public:
    bool lerArquivo(const string &caminho);
    GAP getProblema();
};