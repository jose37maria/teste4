#include "Jardim.h"
#include "Settings.h"
#include "Random.h"

using namespace std;

// Construtor: Cria jardim com dimensoes especificadas
// Aloca dinamicamente matriz 2D e inicializa cada posicao
// Parametros sao armazenados antes de alocar para uso no destrutor
Jardim::Jardim(int lin, int col) : linhas(lin), colunas(col), grelha(nullptr) {
    alocarGrelha();
    inicializarPosicoes();
}

// Destrutor: Liberta toda memoria alocada dinamicamente
// Primeiro liberta cada linha, depois o array de ponteiros
Jardim::~Jardim() {
    if (grelha != nullptr) {
        // Liberta cada linha da matriz
        for (int i = 0; i < linhas; ++i) {
            delete[] grelha[i];
        }
        // Liberta array de ponteiros para linhas
        delete[] grelha;
    }
}

// Aloca dinamicamente a matriz 2D para a grelha
// Primeiro aloca array de ponteiros (uma entrada por linha)
// Depois aloca cada linha como array de Posicoes
// Complexidade: O(linhas * colunas) em espaco
void Jardim::alocarGrelha() {
    // Aloca array de ponteiros para linhas
    grelha = new Posicao*[linhas];

    // Para cada linha, aloca array de Posicoes
    for (int i = 0; i < linhas; ++i) {
        grelha[i] = new Posicao[colunas];
    }
}

// Inicializa cada posicao do jardim com valores aleatorios
// Agua: entre 80-100 (definido em Settings)
// Nutrientes: entre 40-50 (definido em Settings)
// Valores diferentes para cada posicao simulam terreno heterogeneo
void Jardim::inicializarPosicoes() { // NOLINT(readability-make-member-function-const)
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            // Gera valores aleatorios usando limites de Settings
            int agua = Random::getRandom(Settings::Jardim::agua_min, Settings::Jardim::agua_max);
            int nutrientes = Random::getRandom(Settings::Jardim::nutrientes_min, Settings::Jardim::nutrientes_max);

            // Inicializa posicao com valores gerados
            // Chama construtor Posicao(int, int)
            grelha[i][j] = Posicao(agua, nutrientes);
        }
    }
}

// Retorna numero de linhas do jardim
// Metodo const pois nao modifica estado
int Jardim::getLinhas() const {
    return linhas;
}

// Retorna numero de colunas do jardim
// Metodo const pois nao modifica estado
int Jardim::getColunas() const {
    return colunas;
}

// Retorna referencia constante para posicao especificada
// Versao const permite apenas leitura da posicao
// Nao valida indices assumindo validacao feita anteriormente
const Posicao& Jardim::getPosicao(int linha, int coluna) const {
    return grelha[linha][coluna];
}

// Retorna referencia nao-constante para posicao especificada
// Permite modificacao da posicao (ex: plantar, alterar solo)
// Sobrecarga de getPosicao para permitir usos diferentes
Posicao& Jardim::getPosicao(int linha, int coluna) {
    return grelha[linha][coluna];
}