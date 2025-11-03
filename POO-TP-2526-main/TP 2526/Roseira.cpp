#include "Roseira.h"
#include "Posicao.h"
#include "Settings.h"
#include <algorithm>

using namespace std;

// Construtor: Inicializa roseira com reservas iniciais
// Comeca com 25 unidades de agua e 25 de nutrientes
// Valores definidos em Settings
Roseira::Roseira() : Planta() {
    // Roseira comeca com reservas internas
    // Valores obtidos de Settings para facilitar ajustes
    agua = Settings::Roseira::inicial_agua;
    nutrientes = Settings::Roseira::inicial_nutrientes;
}

// Retorna caracter identificador do tipo
// 'r' minusculo representa roseira na interface
char Roseira::getTipo() const {
    return 'r';
}

// Retorna classificacao de beleza
// 'b' indica beleza bonita (considerada esteticamente agradavel)
char Roseira::getBeleza() const {
    return 'b';
}

// Implementa comportamento da roseira a cada instante
// Perde recursos constantemente mas absorve do solo
// Equilibrio delicado entre perda e ganho
void Roseira::passarInstante(Posicao& pos) {
    // Roseira perde 4 unidades de agua por instante
    // Representa transpiracao e manutencao
    agua -= Settings::Roseira::perda_agua;

    // Roseira perde 4 unidades de nutrientes por instante
    // Representa crescimento e manutencao
    nutrientes -= Settings::Roseira::perda_nutrientes;

    // Absorve ate 5 unidades de agua do solo se disponivel
    // Usa min para nao absorver mais do que existe
    int aguaSolo = pos.getAgua();
    int absorverAgua = min(aguaSolo, Settings::Roseira::absorcao_agua);

    // Adiciona agua absorvida (compensando perda anterior)
    agua += absorverAgua;

    // Remove agua absorvida do solo
    pos.setAgua(aguaSolo - absorverAgua);

    // Absorve ate 8 unidades de nutrientes do solo se disponivel
    // Absorcao de nutrientes e maior que de agua
    int nutrientesSolo = pos.getNutrientes();
    int absorverNutrientes = min(nutrientesSolo, Settings::Roseira::absorcao_nutrientes);

    // Adiciona nutrientes absorvidos (compensando perda anterior)
    nutrientes += absorverNutrientes;

    // Remove nutrientes absorvidos do solo
    pos.setNutrientes(nutrientesSolo - absorverNutrientes);

    // Incrementa contador de idade da planta
    instantes_vividos++;
}

// Verifica se roseira ainda esta viva
// Multiplas condicoes de morte possiveis
bool Roseira::estaViva() const {
    // Morte se agua chegar a zero ou menos
    // Morte se nutrientes chegarem a zero ou menos
    // Morte se nutrientes atingirem 200 ou mais (excesso toxico)
    // Todas as condicoes devem ser falsas para planta estar viva
    return agua >= Settings::Roseira::morre_agua_menor &&
           nutrientes >= Settings::Roseira::morre_nutrientes_menor &&
           nutrientes < Settings::Roseira::morre_nutrientes_maior;
}

// Verifica se roseira deve multiplicar-se
// Requer apenas nutrientes acima de limite
// Agua e dividida com nova planta durante multiplicacao
bool Roseira::deveMultiplicar() const {
    // Multiplica se nutrientes maior que 100
    // Limite definido em Settings
    return nutrientes > Settings::Roseira::multiplica_nutrientes_maior;
}