#include "Ferramenta.h"

// Inicializacao do contador static
// Primeira ferramenta tera numero 1
int Ferramenta::proximoNumero = 1;

// Construtor: Atribui numero de serie unico
// Incrementa contador para proxima ferramenta
Ferramenta::Ferramenta() {
    // Atribui numero atual e incrementa para proxima
    numSerie = proximoNumero++;
}

// Retorna numero de serie da ferramenta
// Usado para identificacao e comando 'pega'
int Ferramenta::getNumSerie() const {
    return numSerie;
}