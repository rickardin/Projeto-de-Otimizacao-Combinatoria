#include <iostream>
#include <string>

#include "Criar CSV.hpp"
#include "Ler TXT.hpp"

using namespace std;

int main()
{
    Leitor_TXT leitor;
    if (!leitor.lerArquivo("./Entradas/Designacao1.txt"))
    {
        cerr << "Nao foi possivel ler um arquivo de entrada valido." << endl;
        return 1;
    }

    GAP problema = leitor.getProblema();
    vector<int> resultado = resolver(problema);
    vector<double> cargaFinal(problema.agentes, 0.0);
    double lucroTotal = 0.0;

    cout << "Distribuicao das tarefas:\n";
    for (int tarefa = 0; tarefa < problema.tarefas; tarefa++)
    {
        int agente = resultado[tarefa];
        cargaFinal[agente] += problema.consumo[agente][tarefa];
        lucroTotal += problema.lucro[agente][tarefa];
        cout << "Tarefa " << tarefa << " -> Agente " << agente
             << " | Lucro: " << problema.lucro[agente][tarefa]
             << " | Consumo: " << problema.consumo[agente][tarefa] << '\n';
    }

    cout << "\nCapacidade utilizada:\n";
    for (int agente = 0; agente < problema.agentes; agente++)
    {
        cout << "Agente " << agente << ": " << cargaFinal[agente]
             << " / " << problema.capacidade[agente] << '\n';
    }
    cout << "\nLucro total: " << lucroTotal << endl;

    Criar_CSV csv;
    if (!csv.criarArquivo("./Resultados.csv") || !csv.finalizarArquivo(problema, resultado))
    {
        cerr << "Nao foi possivel criar o arquivo CSV." << endl;
        return 1;
    }
    return 0;
}