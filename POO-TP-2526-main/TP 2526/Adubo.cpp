#include "Adubo.h"
#include "Posicao.h"
#include "Settings.h"

// Construtor: Inicializa pacote cheio
// Capacidade maxima definida em Settings
Adubo::Adubo() : Ferramenta() {
    quantidadeAtual = Settings::Adubo::capacidade;
}

// Retorna caracter identificador
char Adubo::getTipo() const {
    return 'a';
}

// Usa adubo na posicao especificada
// Adiciona dose de nutrientes ao solo
// Subtrai dose do pacote inicial
bool Adubo::usar(Posicao& pos) {
    // Verifica se pacote tem adubo suficiente
    if (quantidadeAtual < Settings::Adubo::dose) {
        return false;  // Pacote vazio ou insuficiente
    }

    // Adiciona nutrientes ao solo
    pos.setNutrientes(pos.getNutrientes() + Settings::Adubo::dose);

    // Subtrai adubo usado do pacote
    quantidadeAtual -= Settings::Adubo::dose;

    return true;  // Uso bem sucedido
}

// Verifica se pacote ainda e utilizavel
// Retorna true se tiver pelo menos uma dose
bool Adubo::estaDisponivel() const {
    return quantidadeAtual >= Settings::Adubo::dose;
}

// Retorna nome para apresentacao
const char* Adubo::getNome() const {
    return "Adubo";
}

// Retorna quantidade atual de adubo
int Adubo::getQuantidadeAtual() const {
    return quantidadeAtual;
}