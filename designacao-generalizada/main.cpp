
#include <iostream>
#include <vector> 
#include <random> // utilizado para gerar números aleatórios no simulated anealing
#include <cmath> // utilizado para a função exp

using namespace std;

// representa o problema de designação generalizada
struct GAP {
    int agentes;
    int tarefas;
    vector<vector<double>> lucro;
    vector<vector<double>> consumo;
    vector<double> capacidade;
};

// Calcula o valor de uma distribuicao de tarefas
double avaliar(const GAP& problema, const vector<int>& solucao,
               const vector<double>& carga, double penalidade) {

    double total = 0;

    for (int j = 0; j < problema.tarefas; j++) {
        total += problema.lucro[solucao[j]][j];
    }

    for (int i = 0; i < problema.agentes; i++) {
        if (carga[i] > problema.capacidade[i]) {
            total -= penalidade * (carga[i] - problema.capacidade[i]);
        }
    }

    return total;
}

// Procura uma boa distribuição das tarefas
vector<int> resolver(GAP& problema) {

    mt19937 gerador(42); // responsável por gerar números aleatórios.

    uniform_int_distribution<int> sorteia_tarefa(0, problema.tarefas - 1);
    uniform_int_distribution<int> sorteia_agente(0, problema.agentes - 1);
    uniform_real_distribution<double> sorteia_prob(0.0, 1.0);

    vector<int> solucao(problema.tarefas, 0);
    vector<double> carga(problema.agentes, 0);

    // Monta uma primeira solucao usando o metodo guloso
    for (int j = 0; j < problema.tarefas; j++) {

        int escolhido = -1;
        double maior_lucro = -1e18;

        for (int i = 0; i < problema.agentes; i++) {

            if (carga[i] + problema.consumo[i][j] <= problema.capacidade[i] &&
                problema.lucro[i][j] > maior_lucro) {

                maior_lucro = problema.lucro[i][j];
                escolhido = i;
            }
        }

        // Se nenhum agente tiver capacidade suficiente,
        // escolhe aquele que apresentar o menor excesso
        if (escolhido == -1) {

            escolhido = 0;

            for (int i = 1; i < problema.agentes; i++) {

                double excesso = carga[i] + problema.consumo[i][j]
                                 - problema.capacidade[i];

                double menor_excesso = carga[escolhido] +
                                       problema.consumo[escolhido][j]
                                       - problema.capacidade[escolhido];

                if (excesso < menor_excesso) {
                    escolhido = i;
                }
            }
        }

        solucao[j] = escolhido;
        carga[escolhido] += problema.consumo[escolhido][j];
    }

    // Guarda a primeira solucao encontrada
    double penalidade = 1000.0;
    double valor = avaliar(problema, solucao, carga, penalidade);

    vector<int> melhor = solucao;
    double melhor_valor = valor;

    // Parâmetros do Simulated Annealing
    double temperatura = 100.0;
    double temperatura_minima = 0.001;
    double resfriamento = 0.999;

    while (temperatura > temperatura_minima) {

        int tarefa = sorteia_tarefa(gerador);
        int agente_antigo = solucao[tarefa];
        int agente_novo = sorteia_agente(gerador);

        if (agente_novo != agente_antigo) {

            // Testa transferir a tarefa para outro agente
            solucao[tarefa] = agente_novo;

            carga[agente_antigo] -= problema.consumo[agente_antigo][tarefa];
            carga[agente_novo] += problema.consumo[agente_novo][tarefa];

            double novo_valor = avaliar(problema, solucao, carga, penalidade);
            double diferenca = novo_valor - valor;

            // Decide se a nova distribuição será aceita
            if (diferenca >= 0 || sorteia_prob(gerador) < exp(diferenca / temperatura)) {

                valor = novo_valor;

                if (valor > melhor_valor) {
                    melhor_valor = valor;
                    melhor = solucao;
                }

            } else {

                // Se a mudança não for aceita, volta a distribuição anterior
                solucao[tarefa] = agente_antigo;

                carga[agente_novo] -= problema.consumo[agente_novo][tarefa];
                carga[agente_antigo] += problema.consumo[agente_antigo][tarefa];
            }
        }

        // Diminui a temperatura a cada tentativa
        temperatura *= resfriamento;
    }

    return melhor;
}

// resolve o problema imprimindo o total se soluções junto com a primeira solução encontrada
int main() {

    GAP problema;

    problema.agentes = 3;
    problema.tarefas = 6;

    problema.capacidade = {15, 15, 15};

    problema.lucro = {
        {12, 18, 10, 22, 15, 19},
        {16, 14, 20, 17, 19, 13},
        {14, 19, 15, 18, 21, 16}
    };

    problema.consumo = {
        {6, 8, 5, 9, 7, 8},
        {7, 6, 8, 7, 8, 5},
        {5, 7, 6, 8, 9, 7}
    };

    // Executa o algoritmo
    vector<int> resultado = resolver(problema); // resultado indica qual agente foi designado para cada tarefa

    vector<double> carga_final(problema.agentes, 0); // carga_final indica a carga final de cada agente (autoexplicativo)
    double lucro_total = 0;

    cout << "Distribuicao das tarefas:\n";

    for (int j = 0; j < problema.tarefas; j++) { // percorre todas as tarefas e indica qual agente foi designado para cada uma

        int agente = resultado[j];

        carga_final[agente] += problema.consumo[agente][j];
        lucro_total += problema.lucro[agente][j];

        cout << "Tarefa " << j << " -> Agente " << agente
             << " | Lucro: " << problema.lucro[agente][j]
             << " | Consumo: " << problema.consumo[agente][j] << endl;
    }

    cout << "\nCapacidade utilizada:\n";

    for (int i = 0; i < problema.agentes; i++) { // indica a carga final de cada agente junto com a capacidade máxima de cada um

        cout << "Agente " << i << ": "
             << carga_final[i] << " / "
             << problema.capacidade[i] << endl;
    }

    cout << "\nLucro total: " << lucro_total << endl;

    return 0;
}
