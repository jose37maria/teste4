#ifndef POSICAO_H
#define POSICAO_H

// A classe Posicao representa uma única célula na grelha do jardim.
// Contém informações sobre as propriedades do solo, planta e ferramenta.
class Planta; // Forward declaration
class Ferramenta;  // Forward declaration
class Posicao {
    int agua;
    int nutrientes;
    Planta* planta;       // Ponteiro para objeto Planta
    Ferramenta* ferramenta;  // Ponteiro para objeto Ferramenta

public:
    Posicao();
    Posicao(int agua, int nutrientes);
    ~Posicao(); // Destrutor limpar planta

    // Getters
    [[nodiscard]] int getAgua() const;
    [[nodiscard]] int getNutrientes() const;
    [[nodiscard]] Planta* getPlanta() const; // Retorna ponteiro
    [[nodiscard]] Ferramenta* getFerramenta() const;  // Retorna ponteiro


    // Setters
    void setAgua(int a);
    void setNutrientes(int n);
    void setPlanta(Planta* p); // Recebe ponteiro
    void setFerramenta(Ferramenta* f);  // Recebe ponteiro

    [[nodiscard]] char getCharParaDesenhar() const;
};

#endif // POSICAO_H

