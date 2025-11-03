#include "Cacto.h"
#include "Posicao.h"
#include "Settings.h"
#include <algorithm>

using namespace std;

// Construtor: Inicializa cacto sem reservas internas
// Cacto comeca sem agua nem nutrientes acumulados
// Contadores de condicoes de morte inicializados a zero
Cacto::Cacto() : Planta(), instantesAguaAlta(0), instantesNutrientesBaixos(0) {
    // Cacto nao tem reservas iniciais
    // Sobrescreve valores do construtor base
    agua = 0;
    nutrientes = 0;
}

// Retorna caracter identificador do tipo
// 'c' minusculo representa cacto na interface
char Cacto::getTipo() const {
    return 'c';
}

// Retorna classificacao de beleza
// 'n' indica beleza neutra (nao e feia nem bonita)
char Cacto::getBeleza() const {
    return 'n';
}

// Implementa comportamento do cacto a cada instante
// Absorve agua e nutrientes do solo
// Atualiza contadores de condicoes de morte
// Parametro pos permite modificacao do solo
void Cacto::passarInstante(Posicao& pos) {
    // Absorve 25 porcento da agua existente no solo
    // Percentagem definida em Settings.h
    int aguaSolo = pos.getAgua();
    int absorverAgua = (aguaSolo * Settings::Cacto::absorcao_agua_percentagem) / 100;

    // Adiciona agua absorvida as reservas internas
    agua += absorverAgua;

    // Remove agua absorvida do solo
    pos.setAgua(aguaSolo - absorverAgua);

    // Absorve ate 5 unidades de nutrientes do solo
    // Usa min para nao absorver mais do que existe
    int nutrientesSolo = pos.getNutrientes();
    int absorverNutrientes = min(nutrientesSolo, Settings::Cacto::absorcao_nutrientes);

    // Adiciona nutrientes absorvidos as reservas internas
    nutrientes += absorverNutrientes;

    // Remove nutrientes absorvidos do solo
    pos.setNutrientes(nutrientesSolo - absorverNutrientes);

    // Atualiza contador de instantes com agua alta no solo
    // Cacto morre se solo tiver muita agua por tempo prolongado
    if (pos.getAgua() > Settings::Cacto::morre_agua_solo_maior) {
        instantesAguaAlta++;
    } else {
        // Reset do contador se condicao deixar de se verificar
        instantesAguaAlta = 0;
    }

    // Atualiza contador de instantes com nutrientes baixos no solo
    // Cacto morre se solo nao tiver nutrientes por tempo prolongado
    if (pos.getNutrientes() < Settings::Cacto::morre_nutrientes_solo_menor) {
        instantesNutrientesBaixos++;
    } else {
        // Reset do contador se condicao deixar de se verificar
        instantesNutrientesBaixos = 0;
    }

    // Incrementa contador de idade da planta
    instantes_vividos++;
}

// Verifica se cacto ainda esta vivo
// Morre por excesso de agua ou falta de nutrientes prolongados
// Retorna false se qualquer condicao de morte for satisfeita
bool Cacto::estaViva() const {
    // Morte por excesso de agua no solo
    // Deve ocorrer por mais de 3 instantes consecutivos
    if (instantesAguaAlta > Settings::Cacto::morre_agua_solo_instantes)
        return false;

    // Morte por falta de nutrientes no solo
    // Deve ocorrer por mais de 3 instantes consecutivos
    if (instantesNutrientesBaixos > Settings::Cacto::morre_nutrientes_solo_instantes)
        return false;

    // Cacto esta vivo se nenhuma condicao de morte for satisfeita
    return true;
}

// Verifica se cacto deve multiplicar-se
// Requer reservas suficientes de agua e nutrientes
// Valores limite definidos em Settings.h
bool Cacto::deveMultiplicar() const {
    // Multiplica se tiver mais de 100 nutrientes E mais de 50 agua
    // Ambas condicoes devem ser verdadeiras
    return nutrientes > Settings::Cacto::multiplica_nutrientes_maior &&
           agua > Settings::Cacto::multiplica_agua_maior;
}