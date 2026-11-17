#include <iostream>
#include <string>
#include "Mochila-Binaria.hpp"
#include "Ler TXT.hpp"
#include "Criar CSV.hpp"

using namespace std;

string selecaoArquivo()
{
    int opcao;
    cout << "Selecione o arquivo de entrada:\n"
         << "1. Mochila10.txt\n"
         << "2. Mochila50.txt\n"
         << "3. Mochila100.txt\n"
         << "4. Mochila200.txt\n"
         << "5. Mochila300.txt\n"
         << "6. Mochila500.txt\n"
         << "7. Mochila1000.txt\n"
         << "8. Mochila1250.txt\n"
         << "9. Mochila1500.txt\n"
         << "10. Mochila2000.txt\n"
         << "11. Mochila2500.txt\n"
         << "12. Mochila3000.txt\n"
         << "13. Mochila4000.txt\n"
         << "14. Mochila5000.txt\n"
         << ">> ";
    while (true)
    {
        cin >> opcao;
        switch (opcao)
        {
        case 1:
            return "./Entradas/Mochila10.txt";
        case 2:
            return "./Entradas/Mochila50.txt";
        case 3:
            return "./Entradas/Mochila100.txt";
        case 4:
            return "./Entradas/Mochila200.txt";
        case 5:
            return "./Entradas/Mochila300.txt";
        case 6:
            return "./Entradas/Mochila500.txt";
        case 7:
            return "./Entradas/Mochila1000.txt";
        case 8:
            return "./Entradas/Mochila1250.txt";
        case 9:
            return "./Entradas/Mochila1500.txt";
        case 10:
            return "./Entradas/Mochila2000.txt";
        case 11:
            return "./Entradas/Mochila2500.txt";
        case 12:
            return "./Entradas/Mochila3000.txt";
        case 13:
            return "./Entradas/Mochila4000.txt";
        case 14:
            return "./Entradas/Mochila5000.txt";
        default:
            cout << "Opcao invalida. Por favor, selecione uma opcao valida." << endl;
            break;
        }
    }
}

int main()
{
    int iteracoes;
    cout << "Digite o numero de iteracoes: ";
    cin >> iteracoes;

    int tabu;
    cout << "Digite o numero de rodadas tabu: ";
    cin >> tabu;

    string caminhoArquivo = selecaoArquivo();

    Leitor_TXT leitor;
    leitor.lerArquivo(caminhoArquivo);
    int capacidade = leitor.getCapacidade();

    Mochila mochila(capacidade, tabu);
    vector<int> valores = leitor.getValores();
    vector<int> pesos = leitor.getPesos();
    vector<Item> itens;

    for (int i = 0; i < valores.size(); i++)
    {
        itens.push_back(Item(pesos[i], valores[i]));
    }

    mochila.setItens(itens);

    vector<bool> solucaoInicial = mochila.gerarSolucaoInicial();
    mochila.setSolucaoAtual(solucaoInicial);
    mochila.setMelhorSolucao(solucaoInicial);

    Criar_CSV csv;
    csv.criarArquivo("./Resultados.csv");

    for (int i = 1; i <= iteracoes; i++)
    {
        mochila.avaliarSolucoes(mochila.getSolucaoAtual());
        csv.adicionarIteracao(i, mochila);
    }

    csv.finalizarArquivo(iteracoes, mochila);

    return 0;
}