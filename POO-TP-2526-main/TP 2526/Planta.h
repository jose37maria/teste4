#ifndef TP_2526_PLANTA_H
#define TP_2526_PLANTA_H

class Posicao; // Forward declaration

// Classe abstrata base para todas as plantas
class Planta {
protected:
    int agua;
    int nutrientes;
    int instantes_vividos;

public:
    Planta();
    virtual ~Planta() = default;

    // Métodos virtuais para as classes derivadas
    [[nodiscard]] virtual char getTipo() const = 0;
    [[nodiscard]] virtual char getBeleza() const = 0; // 'f' = feia, 'b' = bonita, 'n' = neutra
    virtual void passarInstante(Posicao& pos) = 0;
    [[nodiscard]] virtual bool estaViva() const = 0;

    // Métodos comuns (podem ser sobrescritos se necessário)
    [[nodiscard]] virtual bool deveMultiplicar() const;

    // Getters
    [[nodiscard]] int getAgua() const;
    [[nodiscard]] int getNutrientes() const;
    [[nodiscard]] int getInstantesVividos() const;
};


#endif //TP_2526_PLANTA_H