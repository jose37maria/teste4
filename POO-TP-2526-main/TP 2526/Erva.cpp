#include "Erva.h"
#include "Posicao.h"
#include "Settings.h"

// Construtor: Inicializa erva daninha com reservas minimas
// Comeca com apenas 5 agua e 5 nutrientes
ErvaDaninha::ErvaDaninha() : Planta(), instantesDesdeUltimaMultiplicacao(0) {
    agua = Settings::ErvaDaninha::inicial_agua;
    nutrientes = Settings::ErvaDaninha::inicial_nutrientes;
}

// Retorna caracter identificador do tipo 'e' minusculo representa erva daninha na interface
char ErvaDaninha::getTipo() const {
    return 'e';
}

// Retorna classificacao de beleza
// 'f' indica beleza feia (considerada indesejavel)
char ErvaDaninha::getBeleza() const {
    return 'f';
}

// Implementa comportamento da erva daninha a cada instante
// Absorve pequenas quantidades de recursos constantemente
// Nao perde recursos, apenas acumula
void ErvaDaninha::passarInstante(Posicao& pos) {
    // Absorve 1 unidade de agua do solo se disponivel
    // Verificacao previne absorver de solo vazio
    int aguaSolo = pos.getAgua();
    if (aguaSolo >= Settings::ErvaDaninha::absorcao_agua) {
        // Adiciona agua as reservas internas
        agua += Settings::ErvaDaninha::absorcao_agua;

        // Remove agua absorvida do solo
        pos.setAgua(aguaSolo - Settings::ErvaDaninha::absorcao_agua);
    }

    // Absorve 1 unidade de nutrientes do solo se disponivel
    // Mesmo padrao de verificacao que agua
    int nutrientesSolo = pos.getNutrientes();
    if (nutrientesSolo >= Settings::ErvaDaninha::absorcao_nutrientes) {
        // Adiciona nutrientes as reservas internas
        nutrientes += Settings::ErvaDaninha::absorcao_nutrientes;

        // Remove nutrientes absorvidos do solo
        pos.setNutrientes(nutrientesSolo - Settings::ErvaDaninha::absorcao_nutrientes);
    }

    // Incrementa contadores de tempo
    // Idade total da planta
    instantes_vividos++;

    // Tempo desde ultima multiplicacao
    instantesDesdeUltimaMultiplicacao++;
}

// Verifica se erva daninha ainda esta viva
// Unica condicao de morte e idade maxima
// Morre automaticamente apos 60 instantes
bool ErvaDaninha::estaViva() const {
    // Morte por velhice apos limite de instantes
    // Limite definido em Settings (60 instantes)
    return instantes_vividos < Settings::ErvaDaninha::morre_instantes;
}

// Verifica se erva daninha deve multiplicar-se
// Requer nutrientes suficientes E tempo desde ultima multiplicacao
// Implementa cooldown entre multiplicacoes
bool ErvaDaninha::deveMultiplicar() const {
    // Duas condicoes devem ser satisfeitas:
    // 1. Nutrientes acima de limite (30)
    // 2. Passaram pelo menos 5 instantes desde ultima multiplicacao
    return nutrientes > Settings::ErvaDaninha::multiplica_nutrientes_maior &&
           instantesDesdeUltimaMultiplicacao >= Settings::ErvaDaninha::multiplica_instantes;
}

// Reseta contador de multiplicacao
// Chamado apos multiplicacao bem sucedida
// Inicia novo periodo de cooldown - o objetivo do cooldown é não termos multiplicações excessivas
void ErvaDaninha::resetarMultiplicacao() {
    instantesDesdeUltimaMultiplicacao = 0;
}