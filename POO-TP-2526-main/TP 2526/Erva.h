#ifndef TP_2526_ERVA_H
#define TP_2526_ERVA_H

#include "Planta.h"

class ErvaDaninha : public Planta {
    int instantesDesdeUltimaMultiplicacao;

public:
    ErvaDaninha();
    ~ErvaDaninha() override = default;

    [[nodiscard]] char getTipo() const override;
    [[nodiscard]] char getBeleza() const override;
    void passarInstante(Posicao& pos) override;
    [[nodiscard]] bool estaViva() const override;
    [[nodiscard]] bool deveMultiplicar() const override;

    void resetarMultiplicacao();
};

#endif //TP_2526_ERVA_H