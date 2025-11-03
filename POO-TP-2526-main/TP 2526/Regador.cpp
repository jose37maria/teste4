#include "Regador.h"
#include "Posicao.h"
#include "Settings.h"

// Construtor: Inicializa regador cheio
// Capacidade maxima definida em Settings
Regador::Regador() : Ferramenta() {
    aguaAtual = Settings::Regador::capacidade;
}

// Retorna caracter identificador
char Regador::getTipo() const {
    return 'g';
}

// Usa regador na posicao especificada
// Adiciona dose de agua ao solo
// Subtrai dose do regador
bool Regador::usar(Posicao& pos) {
    // Verifica se regador tem agua suficiente
    if (aguaAtual < Settings::Regador::dose) {
        return false;  // Regador vazio ou insuficiente
    }

    // Adiciona agua ao solo
    pos.setAgua(pos.getAgua() + Settings::Regador::dose);

    // Subtrai agua usada do regador
    aguaAtual -= Settings::Regador::dose;

    return true;  // Uso bem sucedido
}

// Verifica se regador ainda e utilizavel
// Retorna true se tiver pelo menos uma dose
bool Regador::estaDisponivel() const {
    return aguaAtual >= Settings::Regador::dose;
}

// Retorna nome para apresentacao
const char* Regador::getNome() const {
    return "Regador";
}

// Retorna quantidade atual de agua
int Regador::getAguaAtual() const {
    return aguaAtual;
}