#ifndef TP_2526_TESOURA_H
#define TP_2526_TESOURA_H

#include "Ferramenta.h"

// Classe Tesoura
// Deriva de Ferramenta, implementando comportamento especifico
// Caracteristicas:
// - Elimina plantas feias na posicao
// - Nunca se desgasta
// - Sempre disponivel para uso
class Tesoura : public Ferramenta {
public:
    // Construtor: Inicializa tesoura
    // Nao tem recursos consumiveis
    Tesoura();

    // Destrutor: Usa implementacao default
    ~Tesoura() override = default;

    // Implementacoes dos metodos virtuais

    // Retorna 't' identificando tesoura
    [[nodiscard]] char getTipo() const override;

    // Usa tesoura na posicao especificada
    // Elimina planta se for feia
    // Sempre retorna true (nunca se esgota)
    bool usar(Posicao& pos) override;

    // Verifica se tesoura esta disponivel
    // Sempre retorna true (nunca se desgasta)
    [[nodiscard]] bool estaDisponivel() const override;

    // Retorna nome para apresentacao
    [[nodiscard]] const char* getNome() const override;
};

#endif //TP_2526_TESOURA_H