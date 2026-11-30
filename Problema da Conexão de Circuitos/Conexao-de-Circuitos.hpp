#include <vector>
#include <utility>

using namespace std;

class Componente
{
private:
    double _posX;
    double _posY;
    int _conexoesMaximas;
    int _conexoesRestantes;
public:
    // =============== Construtor =============== //
    Componente(double posX, double posY, int conexoesMaximas);
    // =============== Construtor =============== //

    // =============== Getters e Setters =============== //
    double getPosX();
    void setPosX(double posX);
    double getPosY();
    void setPosY(double posY);
    int getConexoesMaximas();
    void setConexoesMaximas(int conexoesMaximas);
    int getConexoesRestantes();
    void setConexoesRestantes(int conexoesRestantes);
    // =============== Getters e Setters =============== //

    // =============== Métodos =============== //
    bool conectar(Componente &outroComponente);
    // =============== Métodos =============== //
};

class Conexao_de_Circuitos
{
private:
    int _numeroPontosASeremConectados;
    int _numeroTotalDeConexoes;
    vector<Componente> _componentes;
    vector<pair<int, int>> _conexoes;
public:
    // =============== Construtor =============== //
    Conexao_de_Circuitos(int numeroPontosASeremConectados, int numeroTotalDeConexoes);
    // =============== Construtor =============== //

    // =============== Getters e Setters =============== //
    int getNumeroPontosASeremConectados();
    void setNumeroPontosASeremConectados(int numeroPontosASeremConectados);
    int getNumeroTotalDeConexoes();
    void setNumeroTotalDeConexoes(int numeroTotalDeConexoes);
    vector<Componente> getComponentes();
    void setComponentes(vector<Componente> componentes);
    vector<pair<int, int>> getConexoes();
    // =============== Getters e Setters =============== //

    // =============== Métodos =============== //
    void adicionarComponente(Componente componente);
    bool conectarComponentes(int idComponente1, int idComponente2);
    bool otimizarConexoes();
    // =============== Métodos =============== //
};