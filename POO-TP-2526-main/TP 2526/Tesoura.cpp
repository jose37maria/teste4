#include "Tesoura.h"
#include "Posicao.h"
#include "Planta.h"

// Construtor: Inicializa tesoura
// Nao tem atributos adicionais
Tesoura::Tesoura() : Ferramenta() {

}

// Retorna caracter identificador
char Tesoura::getTipo() const {
    return 't';
}

// Usa tesoura na posicao especificada
// Elimina planta se classificacao de beleza for 'f' (feia)
bool Tesoura::usar(Posicao& pos) {
    // Obtem planta na posicao
    Planta* planta = pos.getPlanta();

    // Verifica se existe planta
    if (planta == nullptr) {
        return true;  // Sem planta, nada a fazer
    }

    // Verifica se planta e feia
    if (planta->getBeleza() == 'f') {
        // Remove planta feia
        pos.setPlanta(nullptr);
    }

    // Tesoura nunca se esgota
    return true;
}

// Verifica se tesoura esta disponivel
bool Tesoura::estaDisponivel() const {
    return true;
}

// Retorna nome para apresentacao
const char* Tesoura::getNome() const {
    return "Tesoura de Poda";
}