#include "Exotica.h"
//#include "Posicao.h"

// Construtor: Inicializa planta exotica com valores basicos
// Valores atuais sao placeholder
// O resto a tratar na meta 2
Exotica::Exotica() : Planta() {
    // Valores iniciais placeholder
    agua = 10;
    nutrientes = 10;
}

// Retorna caracter identificador do tipo
// 'x' minusculo representa planta exotica na interface
char Exotica::getTipo() const {
    return 'x';
}

// Retorna classificacao de beleza
// Beleza neutra a fim de testes
char Exotica::getBeleza() const {
    return 'n';
}

// Implementa comportamento da planta exotica a cada instante
// Implementacao atual
void Exotica::passarInstante(Posicao& pos) {
    // Por enquanto apenas incrementa idade
    instantes_vividos++;
}

// Verifica se planta exotica ainda esta viva
// Atualmente nunca morre
// Meta 2: Definir condicoes de morte
bool Exotica::estaViva() const {
    // Placeholder: sempre viva
    return true;
}

// Verifica se planta exotica deve multiplicar-se
// Atualmente nunca se multiplica
// Meta 2: Definir condicoes de multiplicacao
bool Exotica::deveMultiplicar() const {
    // Placeholder: nunca multiplica
    // Meta 2: Implementar logica de multiplicacao
    return false;
}