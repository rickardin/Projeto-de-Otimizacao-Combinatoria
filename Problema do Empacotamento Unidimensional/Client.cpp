#include <iostream>
#include <string>
#include "PEU.hpp"
#include "Criar CSV.hpp"
#include "Ler TXT.hpp"

using namespace std;

string selecionarArquivo()
{
    while (true)
    {
        int opcao;
        cout << "Selecione o arquivo de entrada:" << endl
             << "1. PEU1.txt" << endl
             << "2. PEU2.txt" << endl
             << "3. PEU3.txt" << endl
             << "4. PEU4.txt" << endl
             << "5. PEU5.txt" << endl
             << ">> ";
        cin >> opcao;

        switch (opcao)
        {
            case 1:
                return "./Entradas/PEU1.txt";
            case 2:
                return "./Entradas/PEU2.txt";
            case 3:
                return "./Entradas/PEU3.txt";
            case 4:
                return "./Entradas/PEU4.txt";
            case 5:
                return "./Entradas/PEU5.txt";
            default:
                cout << "Opcao invalida. Tente novamente." << endl;
                break;
        }
    }
}

int main()
{
    string caminhoArquivo = selecionarArquivo();

    Leitor_TXT leitor;
    leitor.lerArquivo(caminhoArquivo);

    if (leitor.getCapacidadeMaxima() <= 0 || leitor.getQuantidadeItens() <= 0)
    {
        cerr << "Erro ao ler o arquivo de entrada. Encerrando o programa." << endl;
        return 1;
    }

    PEU peu(leitor.getQuantidadeItens());

    for (int tamanho : leitor.getTamanhoItens())
    {
        peu.adicionarItem(Item(tamanho));
    }

    peu.iniciarPEU(leitor.getCapacidadeMaxima());
    peu.otimizarRecipientes();

    Criar_CSV criadorCSV;
    criadorCSV.criarArquivo("Resultados.csv");
    criadorCSV.finalizarArquivo(peu);

    return 0;
}