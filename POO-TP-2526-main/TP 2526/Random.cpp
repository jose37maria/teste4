#include "Random.h"

mt19937 Random::engine(random_device{}());

int Random::getRandom(int min, int max) {
    uniform_int_distribution<int> distribuicao(min, max);
    return distribuicao(engine);
}

int Random::getRandom(int max) {
    uniform_int_distribution<int> distribuicao(0, max);
    return distribuicao(engine);
}
