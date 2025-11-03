#ifndef TP_2526_ADUBO_H
#define TP_2526_ADUBO_H

#include "Ferramenta.h"

// Classe Adubo
// Deriva de Ferramenta

class Adubo : public Ferramenta {
    // Quantidade atual de adubo no pacote
    // Inicialmente igual a capacidade maxima
    // Decrementado a cada uso
    int quantidadeAtual;

public:
    // Construtor: Inicializa pacote cheio
    // Capacidade obtida de Settings.h
    Adubo();

    // Destrutor: Usa implementacao default
    ~Adubo() override = default;

    // Retorna 'a' identificando adubo
    [[nodiscard]] char getTipo() const override;

    // Usa adubo na posicao especificada
    // Adiciona nutrientes ao solo e subtrai do pacote
    // Retorna false se pacote vazio
    bool usar(Posicao& pos) override;

    // Verifica se pacote ainda tem adubo
    [[nodiscard]] bool estaDisponivel() const override;

    // Retorna nome para apresentacao
    [[nodiscard]] const char* getNome() const override;

    // Getter especifico: retorna quantidade atual
    [[nodiscard]] int getQuantidadeAtual() const;
};

#endif //TP_2526_ADUBO_H