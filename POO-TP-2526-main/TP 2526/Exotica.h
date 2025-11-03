#ifndef TP_2526_EXOTICA_H
#define TP_2526_EXOTICA_H

#include "Planta.h"


class Exotica : public Planta {

public:
    Exotica();
    ~Exotica() override = default;

    [[nodiscard]] char getTipo() const override;
    [[nodiscard]] char getBeleza() const override;
    void passarInstante(Posicao& pos) override;
    [[nodiscard]] bool estaViva() const override;
    [[nodiscard]] bool deveMultiplicar() const override;
};


#endif //TP_2526_EXOTICA_H