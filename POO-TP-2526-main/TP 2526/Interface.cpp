#include "Interface.h"
#include "Posicao.h"
#include <iostream>

using namespace std;

// Mostra mensagem inicial de boas-vindas
// Apresentada uma unica vez ao iniciar programa
// Informa utilizador sobre primeiro comando necessario
void Interface::desenhaBoasVindas() {
    cout << "--- Simulador de Jardim POO (2025/2026) ---" << endl;
    cout << "Bem-vindo! Por favor, comece por criar o jardim com o comando:" << endl;
    cout << "jardim <linhas> <colunas>" << endl;
}

// Desenha representacao visual completa do jardim
// Inclui reguas de coordenadas e indicador de instante
// Implementa prioridades de visualizacao
void Interface::desenhaJardim(const Jardim* jardim, int jardineiroLinha, int jardineiroColuna, int instante) {
    // Verifica se jardim existe antes de desenhar
    if (!jardim) return;

    int linhas = jardim->getLinhas();
    int colunas = jardim->getColunas();

    // Desenha regua superior com letras das colunas
    // Espacos iniciais para alinhar com regua lateral
    cout << "  ";

    // Imprime letra para cada coluna (A, B, C, ...)
    for (int j = 0; j < colunas; ++j) {
        cout << static_cast<char>('A' + j);
    }

    // Mostra instante atual alinhado a direita
    cout << "   Instante: " << instante << endl;

    // Desenha cada linha da grelha
    for (int i = 0; i < linhas; ++i) {
        // Regua lateral: letra identificadora da linha
        // Maiuscula para distinguir de conteudo do jardim
        cout << static_cast<char>('A' + i) << " ";

        // Desenha cada coluna da linha atual
        for (int j = 0; j < colunas; ++j) {
            char c;

            // Prioridade maxima: Jardineiro
            // Sistema usa coordenadas 1-based para jardineiro
            // Conversao para 0-based para comparacao com indices
            if (jardineiroLinha == i + 1 && jardineiroColuna == j + 1) {
                c = '*';
            } else {
                // Prioridades restantes tratadas por Posicao
                // Ordem: planta > ferramenta > vazio
                c = jardim->getPosicao(i, j).getCharParaDesenhar();
            }

            // Imprime caracter sem espacos para formar grelha compacta
            cout << c;
        }

        // Nova linha apos cada linha da grelha
        cout << endl;
    }

    // Separador visual para delimitar jardim
    cout << "--------------------------" << endl;
}

// Pede e le comando do utilizador
// Le linha completa permitindo comandos com espacos
// Trata falha de leitura retornando comando 'fim'
string Interface::obterComando() {
    // Prompt visual para indicar espera de comando
    cout << "> ";

    string linha;

    // Le linha completa ate enter
    // Permite comandos com multiplos parametros
    getline(cin, linha);

    // Verifica falha de leitura ou EOF
    // Retorna 'fim' para terminar programa
    if (cin.fail()) {
        return "fim";
    }

    return linha;
}

// Mostra mensagem na consola
// Usado para feedback de comandos e erros
// Adiciona quebra de linha automaticamente
void Interface::mostrarMensagem(const string& msg)  const{
    cout << msg << endl;
}