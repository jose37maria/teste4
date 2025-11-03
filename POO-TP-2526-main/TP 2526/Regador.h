#ifndef TP_2526_REGADOR_H
#define TP_2526_REGADOR_H

#include "Ferramenta.h"

// Classe Regador
// Deriva de Ferramenta, implementando comportamento especifico
// Caracteristicas:
// - Capacidade inicial de 200 unidades de agua
// - Adiciona 10 unidades ao solo por uso
// - Torna-se inutilizavel quando vazio
class Regador : public Ferramenta {
    // Quantidade atual de agua no regador
    int aguaAtual;

public:
    // Construtor: Inicializa regador cheio
    // Capacidade obtida de Settings
    Regador();

    // Destrutor: Usa implementacao default
    ~Regador() override = default;

    // Implementacoes dos metodos virtuais

    // Retorna 'g' identificando regador
    [[nodiscard]] char getTipo() const override;

    // Usa regador na posicao especificada
    // Adiciona agua ao solo e subtrai do regador
    // Retorna false se regador vazio
    bool usar(Posicao& pos) override;

    // Verifica se regador ainda tem agua
    [[nodiscard]] bool estaDisponivel() const override;

    // Retorna nome para apresentacao
    [[nodiscard]] const char* getNome() const override;

    // Getter especifico: retorna agua atual
    [[nodiscard]] int getAguaAtual() const;
};

#endif //TP_2526_REGADOR_H