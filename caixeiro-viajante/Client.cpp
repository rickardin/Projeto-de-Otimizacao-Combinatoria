#include <iostream>
#include <string>

#include "Caixeiro-Viajante.hpp"
#include "Criar CSV.hpp"
#include "Ler TXT.hpp"

using namespace std;

int main()
{
    Leitor_TXT leitor;
    if (!leitor.lerArquivo("./Entradas/Cidades1.txt"))
    {
        cerr << "Nao foi possivel ler um arquivo de entrada valido." << endl;
        return 1;
    }

    Caixeiro_Viajante problema(leitor.getCidades());
    problema.resolver();

    cout << "Distancia inicial: " << problema.getDistanciaInicial() << endl;
    cout << "Distancia final: " << problema.getDistanciaFinal() << endl;
    cout << "Rota: ";
    vector<int> rota = problema.getRotaFinal();
    for (int cidade : rota)
    {
        cout << cidade << " -> ";
    }
    cout << rota[0] << endl;

    Criar_CSV csv;
    if (!csv.criarArquivo("./Resultados.csv") || !csv.finalizarArquivo(problema))
    {
        cerr << "Nao foi possivel criar o arquivo CSV." << endl;
        return 1;
    }
    return 0;
}