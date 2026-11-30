#include <iostream>
#include <string>
#include <vector>
#include "Conexao-de-Circuitos.hpp"
#include "Criar CSV.hpp"
#include "Ler TXT.hpp"

using namespace std;

string selecionarArquivo()
{
    while (true)
    {
        int opcao;
        cout << "Selecione o arquivo de entrada:" << endl
             << "1. Circuito1.txt" << endl
             << "2. Circuito2.txt" << endl
             << "3. Circuito3.txt" << endl
             << "4. Circuito4.txt" << endl
             << "5. Circuito5.txt" << endl
             << ">> ";

        if (!(cin >> opcao))
        {
            return "";
        }

        switch (opcao)
        {
        case 1:
            return "./Entradas/Circuito1.txt";
        case 2:
            return "./Entradas/Circuito2.txt";
        case 3:
            return "./Entradas/Circuito3.txt";
        case 4:
            return "./Entradas/Circuito4.txt";
        case 5:
            return "./Entradas/Circuito5.txt";
        default:
            cout << "Opcao invalida. Tente novamente." << endl;
            break;
        }
    }
}

int main()
{
    string caminhoArquivo = selecionarArquivo();
    if (caminhoArquivo.empty())
    {
        cerr << "Opcao de entrada invalida." << endl;
        return 1;
    }

    Leitor_TXT leitor;
    if (!leitor.lerArquivo(caminhoArquivo))
    {
        return 1;
    }

    Conexao_de_Circuitos conexao(
        leitor.getNumeroPontosASeremConectados(),
        leitor.getNumeroTotalDeConexoes());
    vector<double> posicoesX = leitor.getPosicoesX();
    vector<double> posicoesY = leitor.getPosicoesY();
    for (size_t i = 0; i < posicoesX.size(); i++)
    {
        conexao.adicionarComponente(
            Componente(posicoesX[i], posicoesY[i],
                       leitor.getConexoesMaximasPorComponente()));
    }

    if (!conexao.otimizarConexoes())
    {
        cerr << "Nao foi possivel encontrar uma solucao viavel." << endl;
        return 1;
    }

    Criar_CSV csv;
    if (!csv.criarArquivo("./Resultados.csv") || 
        !csv.finalizarArquivo(conexao))
    {
        return 1;
    }
    
    return 0;
}