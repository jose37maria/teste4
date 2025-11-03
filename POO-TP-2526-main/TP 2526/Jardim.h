#ifndef JARDIM_H
#define JARDIM_H

#include "Posicao.h"

// A classe Jardim representa a área de simulação retangular.
// Contém a grelha de posições, mas sem usar coleções da biblioteca standard.
class Jardim {
    int linhas;
    int colunas;
    Posicao** grelha;

public:
    Jardim(int linhas, int colunas);
    ~Jardim();

    [[nodiscard]] int getLinhas() const;
    [[nodiscard]] int getColunas() const;
    Posicao& getPosicao(int linha, int coluna);
    // Getter para acessar uma posição da grelha
    [[nodiscard]] const Posicao& getPosicao(int linha, int coluna) const;

private:
    void alocarGrelha();
    void inicializarPosicoes();
};

#endif // JARDIM_H
