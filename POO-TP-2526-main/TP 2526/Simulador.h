#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "Interface.h"
#include "Jardim.h"
#include "Jardineiro.h"

using namespace std;

// Classe Simulador
// Controlador principal da aplicacao
// Gere estado global, processa comandos e coordena interacoes entre interface, jardim, jardineiro e utilizador
class Simulador {
    // Atributos privados
    // Encapsulamento garante integridade do estado

    Interface ui{};               // Objeto responsavel por interacao com utilizador
    Jardim* jardim;             // Ponteiro para jardim (nullptr ate ser criado)
    Jardineiro jardineiro;      // Objeto Jardineiro
    bool aCorrer;               // Flag de controlo do loop principal
    int instante;               // Contador de instantes decorridos desde inicio

public:
    // Construtor: Inicializa simulador em estado limpo
    // Jardim comeca como nullptr
    // Jardineiro inicializado pelo seu proprio construtor
    // Instante inicial zero
    Simulador();

    // Destrutor: Liberta recursos alocados
    // Jardineiro libertado automaticamente
    ~Simulador();

    // Getter para consulta de estado
    // Metodo const garante que nao modifica estado
    // Retorna instante atual da simulacao
    [[nodiscard]] int getInstante() const { return instante; }

    // Metodo publico principal
    // Inicia loop de execucao do simulador
    // Continua ate comando 'fim' ou erro
    void run();

private:
    // Metodos privados de processamento
    // Cada um responsavel por categoria especifica de comandos
    // Encapsulamento

    // Processa linha de comando completa
    // Extrai comando e encaminha para processador apropriado
    void processarComando(const string& comando);

    // Processa comando 'jardim <linhas> <colunas>'
    // Cria jardim com dimensoes especificadas
    // Valida que jardim ainda nao existe
    void processaComandoJardim(istringstream& iss);

    // Processa comando 'avanca [n]'
    // Avanca n instantes na simulacao
    // Reseta contadores de turno do jardineiro
    // Aplica efeito de ferramentas ativas
    void processaComandoAvanca(istringstream& iss);

    // Processa comandos de listagem: lplantas, lplanta, larea, lsolo, lferr
    // Valida sintaxe e coordenadas
    // Apresenta informacao sobre jardim, plantas e ferramentas
    // Metodo const pois apenas consulta estado
    void processaComandosListagem(const string& cmd, istringstream& iss) const;

    // Processa comandos de acao: colhe, planta, larga, pega, compra
    // Implementa logica de plantacao, colheita e gestao de ferramentas
    // Usa metodos do jardineiro para verificar limites
    // Modifica estado do jardim e do jardineiro
    void processaComandosAcao(const std::string& cmd, std::istringstream& iss);

    // Processa comandos de movimento: e, d, c, b
    // Move jardineiro uma posicao na direcao especificada
    // Valida limites do jardim
    // Verifica contador de movimentos do jardineiro
    void processaComandosMovimento(const string& cmd);

    // Processa comandos entra e sai
    // Controla presenca do jardineiro no jardim
    // Usa metodos do jardineiro para verificar restricoes
    // Implementa limites de uma entrada e saida por turno
    void processaComandosEntradaSaida(const string& cmd, istringstream& iss);

    // Processa comandos de ficheiro: grava, recupera, apaga, executa
    // Metodo const pois apenas valida sintaxe
    void processaComandosFicheiro(const string& cmd, istringstream& iss) const;
};

#endif // SIMULADOR_H