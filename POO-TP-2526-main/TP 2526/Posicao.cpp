#include "Posicao.h"
#include "Planta.h"
#include "Ferramenta.h"

// Construtor: Inicializa posicao vazia
// Agua e nutrientes a zero, sem planta nem ferramenta
Posicao::Posicao() : agua(0), nutrientes(0), planta(nullptr), ferramenta(nullptr) {}

// Construtor parametrizado: Inicializa com valores especificos de solo
// Usado na inicializacao do jardim com valores aleatorios
// Planta e ferramenta inicialmente vazios
Posicao::Posicao(int a, int n) : agua(a), nutrientes(n), planta(nullptr), ferramenta(nullptr) {}

// Destrutor: Liberta memoria da planta se existir
// Garante que nao ha fugas de memoria quando posicao e destruida
Posicao::~Posicao() {
    delete planta;
    delete ferramenta;  // libertacao de ferramenta
}

// Retorna quantidade de agua no solo
int Posicao::getAgua() const {
    return agua;
}

// Retorna quantidade de nutrientes no solo
int Posicao::getNutrientes() const {
    return nutrientes;
}

// Retorna ponteiro para planta presente
// nullptr se nao houver planta
// Permite verificacao e acesso polimorfico a planta(polimorfismo)
Planta* Posicao::getPlanta() const {
    return planta;
}

// Retorna caracter identificador de ferramenta
// '\0' se nao houver ferramenta
// Tipos possiveis: 'g' (regador), 'a' (adubo), 't' (tesoura), 'z' (ferramentaZ)
Ferramenta* Posicao::getFerramenta() const {
    return ferramenta;
}

// Define quantidade de agua no solo
// Permite modificacao por ferramentas ou absorvimento por plantas
// Valor pode ser qualquer inteiro, incluindo zero ou negativos
void Posicao::setAgua(int a) {
    agua = a;
}

// Define quantidade de nutrientes no solo
// Permite modificacao por ferramentas ou absorvimento por plantas
// Valor pode ser qualquer inteiro, incluindo zero ou negativos
void Posicao::setNutrientes(int n) {
    nutrientes = n;
}

// Define planta na posicao
// Liberta planta anterior se existir antes de atribuir nova
// Assume responsabilidade de gestao de memoria da planta
// Parametro nullptr remove planta sem adicionar nova
void Posicao::setPlanta(Planta* p) {
    // Liberta memoria da planta anterior se existir
    // Seguro mesmo se planta for nullptr
    delete planta;
    
    // Atribui nova planta (pode ser nullptr)
    planta = p;
}

// Define ferramenta na posicao
// Caracter '\0' indica ausencia de ferramenta
void Posicao::setFerramenta(Ferramenta* f) {
    delete ferramenta;  // Liberta ferramenta anterior
    ferramenta = f;
}

// Metodo auxiliar para obter caracter a desenhar na interface
// Implementa prioridade de visualizacao: planta > ferramenta > vazio
// Jardineiro tem prioridade maxima mas e tratado em Interface
// Retorna '.' para posicao vazia
char Posicao::getCharParaDesenhar() const {
    if (planta != nullptr) {
        return planta->getTipo();
    }
    if (ferramenta != nullptr) {
        return ferramenta->getTipo();
    }
    return '.';
}