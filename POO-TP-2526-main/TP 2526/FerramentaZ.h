#ifndef TP_2526_FERRAMENTAZ_H
#define TP_2526_FERRAMENTAZ_H

#include "Ferramenta.h"

// Classe FerramentaZ
// Deriva de Ferramenta, implementando comportamento especifico
class FerramentaZ : public Ferramenta {
    // Atributos especificos da FerramentaZ
    int usosRestantes;  //ferramenta com usos limitados

public:
    // Construtor: Inicializa ferramenta
    FerramentaZ();

    // Destrutor: Usa implementacao default
    ~FerramentaZ() override = default;

    // Implementacoes dos metodos virtuais
    // Retorna 'z' identificando ferramentaZ
    [[nodiscard]] char getTipo() const override;

    // Usa ferramenta na posicao especificada
    bool usar(Posicao& pos) override;

    // Verifica se ferramenta esta disponivel
    [[nodiscard]] bool estaDisponivel() const override;

    // Retorna nome para apresentacao
    [[nodiscard]] const char* getNome() const override;
};

#endif //TP_2526_FERRAMENTAZ_H