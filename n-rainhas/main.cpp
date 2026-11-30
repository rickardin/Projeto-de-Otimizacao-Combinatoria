
#include <iostream>
#include <vector>

using namespace std;

//imprime o tabuleiro com as rainhas posicionadas
void mostrar_tabuleiro(vector<int>& posicoes) {
    int n = posicoes.size();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (posicoes[i] == j)
                cout << "Q ";
            else
                cout << ". ";
        }
        cout << endl;
    }
    cout << endl;
}

//resolve o problema com backtracking
void resolver(int linha, int n, vector<int>& posicoes,
              vector<bool>& colunas, vector<bool>& diag1,
              vector<bool>& diag2, int& total, bool& primeira) {

    if (linha == n) {
        total++;

        // mostra só a primeira solução encontrada
        if (!primeira) {
            cout << "Uma das solucoes encontradas:\n";
            mostrar_tabuleiro(posicoes);
            primeira = true;
        }

        return;
    }

    //testa todas as colunas para a linha atual
    for (int col = 0; col < n; col++) {
        int d1 = linha - col + n - 1;
        int d2 = linha + col;

        if (colunas[col] == false &&
            diag1[d1] == false &&
            diag2[d2] == false) {

            posicoes[linha] = col;

            colunas[col] = true;
            diag1[d1] = true;
            diag2[d2] = true;

            resolver(linha + 1, n, posicoes, colunas,
                     diag1, diag2, total, primeira);

            colunas[col] = false;
            diag1[d1] = false;
            diag2[d2] = false;
        }
    }
}

//resolve o problema imprimindo o total de soluções junto com a primeira solução encontrada
int main() {
    int n = 8; //mudando o valor de n para 8, mas pode ser alterado para qualquer valor desejado

    vector<int> posicoes(n, -1);
    vector<bool> colunas(n, false);
    vector<bool> diag1(2 * n - 1, false);
    vector<bool> diag2(2 * n - 1, false);

    int total = 0;
    bool primeira = false;

    resolver(0, n, posicoes, colunas, diag1, diag2, total, primeira);

    cout << "Total de solucoes para N = " << n << ": " << total << endl;

    return 0;
}

