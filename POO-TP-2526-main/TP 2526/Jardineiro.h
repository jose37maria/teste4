#ifndef TP_2526_JARDINEIRO_H
#define TP_2526_JARDINEIRO_H

#include "Ferramenta.h"

// Classe Jardineiro
// Encapsula todo o estado e comportamento do jardineiro
// Responsabilidades:
// - Gerir posicao no jardim
// - Gerir colecao de ferramentas
// - Controlar ferramenta na mao
// - Contar acoes por turno (movimentos, plantacoes, colheitas)
class Jardineiro {
    // Posicao atual no jardim
    // Valores 0,0 indicam que esta fora do jardim
    // Valores 1-based para compatibilidade com coordenadas
    int linha;
    int coluna;

    // Colecao de ferramentas do jardineiro
    // Array dinamico de ponteiros para ferramentas
    // Cresce conforme necessario
    Ferramenta** ferramentas;
    int numFerramentas;         // Numero atual de ferramentas
    int capacidadeFerramentas;  // Capacidade atual do array

    // Indice da ferramenta na mao (-1 se nao tiver nenhuma)
    int indiceFerramentaNaMao;

    // Contadores de acoes por turno
    // Resetados pelo comando 'avanca'
    int movimentosNoTurno;
    int plantacoesNoTurno;
    int colheitasNoTurno;
    bool entrouNoTurno;
    bool saiuNoTurno;

public:
    // Construtor: Inicializa jardineiro fora do jardim
    // Sem ferramentas inicialmente
    Jardineiro();

    // Destrutor: Liberta todas as ferramentas
    ~Jardineiro();

    // Getters de posicao
    [[nodiscard]] int getLinha() const;
    [[nodiscard]] int getColuna() const;
    [[nodiscard]] bool estaNoJardim() const;  // Retorna true se nao estiver em 0,0

    // Setters de posicao
    void setLinha(int l);
    void setColuna(int c);
    void setPosicao(int l, int c);
    void sairDoJardim();  // Define posicao para 0,0

    // Gestao de ferramentas
    void adicionarFerramenta(Ferramenta* f);
    bool removerFerramenta(int numSerie);
    [[nodiscard]] Ferramenta* getFerramenta(int numSerie) const;
    [[nodiscard]] Ferramenta* getFerramentaNaMao() const;
    [[nodiscard]] int getNumFerramentas() const;
    [[nodiscard]] Ferramenta* getFerramentaPorIndice(int indice) const;

    // Controlo de ferramenta na mao
    bool pegarFerramenta(int numSerie);
    void largarFerramenta();

    // Uso de ferramenta ativa
    // Retorna true se usada com sucesso
    // Retorna false se nao tiver ferramenta ou estiver esgotada
    bool usarFerramentaNaMao(Posicao& pos);

    // Gestao de contadores de turno
    void resetarContadoresTurno();

    // Verificacoes de limites de acoes
    [[nodiscard]] bool podeMoverse() const;
    [[nodiscard]] bool podePlantar() const;
    [[nodiscard]] bool podeColher() const;
    [[nodiscard]] bool podeEntrar() const;
    [[nodiscard]] bool podeSair() const;

    // Incremento de contadores
    void incrementarMovimentos();
    void incrementarPlantacoes();
    void incrementarColheitas();
    void marcarEntrada();
    void marcarSaida();

    // Getters de contadores (para debug/info)
    [[nodiscard]] int getMovimentosNoTurno() const;
    [[nodiscard]] int getPlantacoesNoTurno() const;
    [[nodiscard]] int getColheitasNoTurno() const;

private:
    // Metodo auxiliar para expandir array de ferramentas
    void expandirArrayFerramentas();
};

#endif //TP_2526_JARDINEIRO_H