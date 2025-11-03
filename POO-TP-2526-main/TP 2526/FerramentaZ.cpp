#include "FerramentaZ.h"
#include "Posicao.h"

// Construtor: Inicializa ferramenta
FerramentaZ::FerramentaZ() : Ferramenta() {
    // Exemplo: ferramenta com 10 usos
    usosRestantes = 10;
}

// Retorna caracter identificador
char FerramentaZ::getTipo() const {
    return 'z';
}

// Usa ferramenta na posicao especificada
// Implementacao atual e placeholder
bool FerramentaZ::usar(Posicao& pos) {
    // Verifica se ainda tem usos
    if (usosRestantes <= 0) {
        return false;
    }

    // Exemplo: Aumenta agua e nutrientes do solo
    pos.setAgua(pos.getAgua() + 20);
    pos.setNutrientes(pos.getNutrientes() + 20);

    // Decrementa usos
    usosRestantes--;

    return true;
}

// Verifica se ferramenta ainda e utilizavel
bool FerramentaZ::estaDisponivel() const {
    return usosRestantes > 0;
}

// Retorna nome para apresentacao
const char* FerramentaZ::getNome() const {
    return "FerramentaZ";
}