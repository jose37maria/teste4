#ifndef TP_2526_CACTO_H
#define TP_2526_CACTO_H

#include "Planta.h"

class Cacto : public Planta {
    int instantesAguaAlta;
    int instantesNutrientesBaixos;

public:
    Cacto();
    ~Cacto() override = default;

    [[nodiscard]] char getTipo() const override;
    [[nodiscard]] char getBeleza() const override;
    void passarInstante(Posicao& pos) override;
    [[nodiscard]] bool estaViva() const override;
    [[nodiscard]] bool deveMultiplicar() const override;
};



#endif //TP_2526_CACTO_H