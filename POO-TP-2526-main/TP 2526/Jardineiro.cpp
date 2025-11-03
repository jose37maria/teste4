#include "Jardineiro.h"
#include "Settings.h"
//#include "Posicao.h"
//#include <iostream>

// Construtor: Inicializa jardineiro fora do jardim sem ferramentas
Jardineiro::Jardineiro()
    : linha(0), coluna(0),
      ferramentas(nullptr), numFerramentas(0), capacidadeFerramentas(0),
      indiceFerramentaNaMao(-1),
      movimentosNoTurno(0), plantacoesNoTurno(0), colheitasNoTurno(0),
      entrouNoTurno(false), saiuNoTurno(false) {
    // Array de ferramentas sera alocado quando necessario
}

// Destrutor: Liberta todas as ferramentas e array
Jardineiro::~Jardineiro() {
    // Liberta cada ferramenta
    for (int i = 0; i < numFerramentas; i++) {
        delete ferramentas[i];
    }
    // Liberta array de ponteiros
    delete[] ferramentas;
}

// Retorna linha atual (0 se fora do jardim)
int Jardineiro::getLinha() const {
    return linha;
}

// Retorna coluna atual (0 se fora do jardim)
int Jardineiro::getColuna() const {
    return coluna;
}

// Verifica se jardineiro esta no jardim
// Retorna false se posicao for 0,0
bool Jardineiro::estaNoJardim() const {
    return linha != 0 && coluna != 0;
}

// Define linha
void Jardineiro::setLinha(int l) {
    linha = l;
}

// Define coluna
void Jardineiro::setColuna(int c) {
    coluna = c;
}

// Define posicao completa
void Jardineiro::setPosicao(int l, int c) {
    linha = l;
    coluna = c;
}

// Remove jardineiro do jardim
void Jardineiro::sairDoJardim() {
    linha = 0;
    coluna = 0;
}

// Adiciona ferramenta a colecao do jardineiro
// Expande array se necessario
void Jardineiro::adicionarFerramenta(Ferramenta* f) {
    // Verifica se precisa expandir array
    if (numFerramentas >= capacidadeFerramentas) {
        expandirArrayFerramentas();
    }

    // Adiciona ferramenta
    ferramentas[numFerramentas] = f;
    numFerramentas++;
}

// Remove ferramenta pelo numero de serie
// Liberta memoria da ferramenta
// Retorna true se encontrada e removida
bool Jardineiro::removerFerramenta(int numSerie) {
    // Procura ferramenta
    for (int i = 0; i < numFerramentas; i++) {
        if (ferramentas[i]->getNumSerie() == numSerie) {
            // Liberta ferramenta
            delete ferramentas[i];

            // Move ferramentas seguintes para tras
            for (int j = i; j < numFerramentas - 1; j++) {
                ferramentas[j] = ferramentas[j + 1];
            }

            // Decrementa contador
            numFerramentas--;

            // Se era a ferramenta na mao, ajusta indice
            if (indiceFerramentaNaMao == i) {
                indiceFerramentaNaMao = -1;
            } else if (indiceFerramentaNaMao > i) {
                indiceFerramentaNaMao--;
            }

            return true;
        }
    }

    return false;  // Nao encontrada
}

// Retorna ponteiro para ferramenta com numero de serie especificado
// Retorna nullptr se nao encontrada
Ferramenta* Jardineiro::getFerramenta(int numSerie) const {
    for (int i = 0; i < numFerramentas; i++) {
        if (ferramentas[i]->getNumSerie() == numSerie) {
            return ferramentas[i];
        }
    }
    return nullptr;
}

// Retorna ferramenta atualmente na mao
// Retorna nullptr se nao tiver nenhuma
Ferramenta* Jardineiro::getFerramentaNaMao() const {
    if (indiceFerramentaNaMao >= 0 && indiceFerramentaNaMao < numFerramentas) {
        return ferramentas[indiceFerramentaNaMao];
    }
    return nullptr;
}

// Retorna numero total de ferramentas
int Jardineiro::getNumFerramentas() const {
    return numFerramentas;
}

// Retorna ferramenta por indice no array
// Retorna nullptr se indice invalido
Ferramenta* Jardineiro::getFerramentaPorIndice(int indice) const {
    if (indice >= 0 && indice < numFerramentas) {
        return ferramentas[indice];
    }
    return nullptr;
}

// Coloca ferramenta com numero de serie na mao
// Retorna true se encontrada, false caso contrario
bool Jardineiro::pegarFerramenta(int numSerie) {
    // Procura ferramenta
    for (int i = 0; i < numFerramentas; i++) {
        if (ferramentas[i]->getNumSerie() == numSerie) {
            indiceFerramentaNaMao = i;
            return true;
        }
    }
    return false;
}

// Larga ferramenta que esta na mao
// Ferramenta continua na colecao mas nao esta ativa
void Jardineiro::largarFerramenta() {
    indiceFerramentaNaMao = -1;
}

// Usa ferramenta que esta na mao na posicao especificada
// Remove ferramenta se ficar inutilizavel apos uso
// Retorna true se usada com sucesso
bool Jardineiro::usarFerramentaNaMao(Posicao& pos) {
    // Verifica se tem ferramenta na mao
    if (indiceFerramentaNaMao < 0 || indiceFerramentaNaMao >= numFerramentas) {
        return false;
    }

    Ferramenta* f = ferramentas[indiceFerramentaNaMao];

    // Usa ferramenta
    bool sucesso = f->usar(pos);

    // Verifica se ferramenta ficou inutilizavel
    if (!f->estaDisponivel()) {
        // Remove ferramenta inutilizavel
        int numSerie = f->getNumSerie();
        removerFerramenta(numSerie);
        // indiceFerramenta NaMao ja foi ajustado em removerFerramenta
    }

    return sucesso;
}

// Reseta todos os contadores de turno
// Chamado pelo comando 'avanca'
void Jardineiro::resetarContadoresTurno() {
    movimentosNoTurno = 0;
    plantacoesNoTurno = 0;
    colheitasNoTurno = 0;
    entrouNoTurno = false;
    saiuNoTurno = false;
}

// Verifica se jardineiro pode mover-se
// Limite definido em Settings
bool Jardineiro::podeMoverse() const {
    return movimentosNoTurno < Settings::Jardineiro::max_movimentos;
}

// Verifica se jardineiro pode plantar
// Limite definido em Settings
bool Jardineiro::podePlantar() const {
    return plantacoesNoTurno < Settings::Jardineiro::max_plantacoes;
}

// Verifica se jardineiro pode colher
// Limite definido em Settings
bool Jardineiro::podeColher() const {
    return colheitasNoTurno < Settings::Jardineiro::max_colheitas;
}

// Verifica se jardineiro pode entrar
// Limite de uma entrada por turno
bool Jardineiro::podeEntrar() const {
    return !entrouNoTurno;
}

// Verifica se jardineiro pode sair
// Limite de uma saida por turno
bool Jardineiro::podeSair() const {
    return !saiuNoTurno;
}

// Incrementa contador de movimentos
void Jardineiro::incrementarMovimentos() {
    movimentosNoTurno++;
}

// Incrementa contador de plantacoes
void Jardineiro::incrementarPlantacoes() {
    plantacoesNoTurno++;
}

// Incrementa contador de colheitas
void Jardineiro::incrementarColheitas() {
    colheitasNoTurno++;
}

// Marca que jardineiro entrou neste turno
void Jardineiro::marcarEntrada() {
    entrouNoTurno = true;
    saiuNoTurno = false;  // Reset saida
}

// Marca que jardineiro saiu neste turno
void Jardineiro::marcarSaida() {
    saiuNoTurno = true;
    entrouNoTurno = false;  // Reset entrada
}

// Retorna numero de movimentos realizados no turno atual
int Jardineiro::getMovimentosNoTurno() const {
    return movimentosNoTurno;
}

// Retorna numero de plantacoes realizadas no turno atual
int Jardineiro::getPlantacoesNoTurno() const {
    return plantacoesNoTurno;
}

// Retorna numero de colheitas realizadas no turno atual
int Jardineiro::getColheitasNoTurno() const {
    return colheitasNoTurno;
}

// Expande array de ferramentas quando necessario
// Duplica capacidade ou cria array inicial
void Jardineiro::expandirArrayFerramentas() {
    // Define nova capacidade
    int novaCapacidade = (capacidadeFerramentas == 0) ? 4 : capacidadeFerramentas * 2;

    // Aloca novo array
    Ferramenta** novoArray = new Ferramenta*[novaCapacidade];  // NOLINT(modernize-use-auto)

    // Copia ferramentas existentes
    for (int i = 0; i < numFerramentas; i++) {
        novoArray[i] = ferramentas[i];
    }

    // Liberta array antigo
    delete[] ferramentas;

    // Atualiza ponteiro e capacidade
    ferramentas = novoArray;
    capacidadeFerramentas = novaCapacidade;
}