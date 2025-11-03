#ifndef TP_2526_RANDOM_H
#define TP_2526_RANDOM_H

#include <random>

using namespace std;

// Classe Random
// Usa algoritmo Mersenne Twister
class Random {
public:
    Random() = delete;

    // Gera numero aleatorio inteiro entre min e max (inclusive)
    // Distribuicao uniforme garante igual probabilidade
    // Parametros:
    // - min: limite inferior (inclusive)
    // - max: limite superior (inclusive)
    // Retorna: inteiro aleatorio no intervalo [min, max]
    static int getRandom(int min, int max);

    // Gera numero aleatorio inteiro entre 0 e max (inclusive)
    // Parametro:
    // - max: limite superior (inclusive)
    // Retorna: inteiro aleatorio no intervalo [0, max]
    static int getRandom(int max);

private:
    // Motor de geracao de numeros aleatorios
    static mt19937 engine;
};

#endif //TP_2526_RANDOM_H