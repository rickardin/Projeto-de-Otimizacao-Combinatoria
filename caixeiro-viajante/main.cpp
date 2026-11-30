
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Cidade {
    double x, y;
};

// Calcula a distância entre duas cidades
double distancia(Cidade a, Cidade b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;

    return sqrt(dx * dx + dy * dy);
}

// Soma as distâncias de todo o percurso
double calcular_distancia(vector<int>& rota, vector<vector<double>>& dist) {
    double total = 0;
    int n = rota.size();

    for (int i = 0; i < n; i++) {
        int proxima = (i + 1) % n;
        total += dist[rota[i]][rota[proxima]];
    }

    return total;
}

// Escolhe a cidade mais próxima que ainda não foi visitada
vector<int> montar_rota(vector<vector<double>>& dist) {
    int n = dist.size();

    vector<int> rota;
    vector<bool> visitada(n, false);

    int atual = 0;
    rota.push_back(atual);
    visitada[atual] = true;

    for (int i = 1; i < n; i++) {
        int proxima = -1;
        double menor = 1e18;

        for (int j = 0; j < n; j++) {
            if (!visitada[j] && dist[atual][j] < menor) {
                menor = dist[atual][j];
                proxima = j;
            }
        }

        rota.push_back(proxima);
        visitada[proxima] = true;
        atual = proxima;
    }

    return rota;
}

// Tenta diminuir a distância trocando trechos da rota
void melhorar(vector<int>& rota, vector<vector<double>>& dist) {
    int n = rota.size();
    bool mudou = true;

    while (mudou) {
        mudou = false;

        for (int i = 0; i < n - 2; i++) {
            for (int j = i + 2; j < n; j++) {

                if (i == 0 && j == n - 1)
                    continue;

                int a = rota[i];
                int b = rota[i + 1];
                int c = rota[j];
                int d = rota[(j + 1) % n];

                double antiga = dist[a][b] + dist[c][d];
                double nova = dist[a][c] + dist[b][d];

                if (nova < antiga) {
                    reverse(rota.begin() + i + 1, rota.begin() + j + 1);
                    mudou = true;
                }
            }
        }
    }
}

// código principal
int main() {
    vector<Cidade> cidades = {
        {0, 0}, {2, 6}, {5, 2}, {6, 8},
        {8, 3}, {1, 9}, {9, 7}, {4, 5}
    };

    int n = cidades.size();

    // Calcula a distancia entre todas as cidades
    vector<vector<double>> dist(n, vector<double>(n, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist[i][j] = distancia(cidades[i], cidades[j]);
        }
    }

    // Monta uma primeira rota
    vector<int> rota = montar_rota(dist);

    cout << "Distancia inicial: "
         << calcular_distancia(rota, dist) << endl;

    // Tenta melhorar o percurso
    melhorar(rota, dist);

    cout << "Distancia final: "
         << calcular_distancia(rota, dist) << endl;

    cout << "Rota: ";

    for (int cidade : rota) {
        cout << cidade << " -> ";
    }

    cout << rota[0] << endl;

    return 0;
}
