#include <iostream>
#include <string>

#include "Criar CSV.hpp"
#include "Ler TXT.hpp"
#include "N-Rainhas.hpp"

using namespace std;

string selecionarArquivo()
{
    int opcao;
    cout << "Selecione o arquivo de entrada:\n"
         << "1. N4.txt\n"
         << "2. N8.txt\n"
         << "3. N10.txt\n"
         << ">> ";
    if (!(cin >> opcao))
    {
        return "";
    }

    switch (opcao)
    {
    case 1:
        return "./Entradas/N4.txt";
    case 2:
        return "./Entradas/N8.txt";
    case 3:
        return "./Entradas/N10.txt";
    default:
        return "";
    }
}

int main()
{
    string caminho = selecionarArquivo();
    Leitor_TXT leitor;
    if (caminho.empty() || !leitor.lerArquivo(caminho))
    {
        cerr << "Nao foi possivel ler um arquivo de entrada valido." << endl;
        return 1;
    }

    N_Rainhas problema(leitor.getN());
    problema.calcular();

    vector<int> solucao = problema.getPrimeiraSolucao();
    cout << "Uma das solucoes encontradas:\n";
    for (int linha = 0; linha < problema.getN(); linha++)
    {
        for (int coluna = 0; coluna < problema.getN(); coluna++)
        {
            cout << (solucao[linha] == coluna ? "Q " : ". ");
        }
        cout << '\n';
    }
    cout << "Total de solucoes para N = " << problema.getN()
         << ": " << problema.getTotalSolucoes() << endl;

    Criar_CSV csv;
    if (!csv.criarArquivo("./Resultados.csv") || !csv.finalizarArquivo(problema))
    {
        cerr << "Nao foi possivel criar o arquivo CSV." << endl;
        return 1;
    }
    return 0;
}