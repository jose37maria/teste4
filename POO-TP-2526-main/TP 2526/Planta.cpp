#include "Planta.h"

// Construtor: Inicializa atributos comuns a zero
// Cada planta derivada pode sobrescrever valores iniciais
// Instantes vividos comeca em zero para todas
Planta::Planta() : agua(0), nutrientes(0), instantes_vividos(0) {}

// Retorna quantidade de agua acumulada na planta
// Agua interna e distinta da agua do solo
int Planta::getAgua() const {
    return agua;
}

// Retorna quantidade de nutrientes acumulados na planta
// Nutrientes internos sao distintos dos nutrientes do solo
int Planta::getNutrientes() const {
    return nutrientes;
}

// Retorna numero de instantes que a planta viveu
// Usado para determinar morte por idade (ex: erva daninha)
int Planta::getInstantesVividos() const {
    return instantes_vividos;
}

// Metodo virtual
// Retorna false indicando que planta nao se multiplica
// Classes derivadas sobrescrevem para implementar multiplicacao
bool Planta::deveMultiplicar() const {
    return false;
}