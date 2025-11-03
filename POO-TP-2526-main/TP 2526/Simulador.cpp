#include "Simulador.h"
#include "Interface.h"
#include "Jardim.h"
#include "Cacto.h"
#include "Roseira.h"
#include "Erva.h"
#include "Exotica.h"
#include "Ferramenta.h"
#include "Regador.h"
#include "Adubo.h"
#include "Tesoura.h"
#include "FerramentaZ.h"
#include <iostream>
#include <sstream>
#include <string>
#include <cctype>

using namespace std;

// Construtor: Inicializa todos os atributos ao estado inicial
// Jardim comeca como nullptr pois so sera criado por comando do utilizador
// Jardineiro comeca fora do jardim (posicao 0,0 indica exterior)
// Flags de controlo de turno inicializadas a false
// Instante inicial = zero
Simulador::Simulador() : jardim(nullptr), jardineiro(), aCorrer(false), instante(0) {}

// Destrutor: Liberta memoria alocada dinamicamente para o jardim
Simulador::~Simulador() {
    delete jardim;
}

// Loop principal da aplicacao
// Continua ate o utilizador executar comando 'fim'
// Cada iteracao desenha o jardim (se existir) e processa um comando
void Simulador::run() {
    aCorrer = true;
    ui.desenhaBoasVindas();

    while (aCorrer) {
        if (jardim != nullptr) {
            ui.desenhaJardim(jardim, jardineiro.getLinha(), jardineiro.getColuna(), instante);
        }

        string linhaComando = ui.obterComando();
        if (linhaComando.empty()) {
            continue;
        }
        processarComando(linhaComando);
    }
}

// Processa comando recebido do utilizador
// Extrai primeira palavra (comando) e encaminha para metodo apropriado
// Converte comando para minusculas para uniformizar validacao
void Simulador::processarComando(const string& linhaComando) {
    istringstream iss(linhaComando);
    string cmd;
    iss >> cmd;

    // Converte comando para minusculas
    // Permite que utilizador escreva 'Jardim', 'JARDIM' ou 'jardim'
    for (char &c : cmd) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }

    // Encaminha comando para metodo de processamento apropriado
    // Primeiro verifica se e comando 'jardim' pois este e obrigatorio
    if (cmd == "jardim") {
        processaComandoJardim(iss);
    }
    // Verifica se jardim foi criado antes de permitir outros comandos
    // Excepcoes: 'executa' e 'fim' podem ser executados sem jardim
    else if (jardim == nullptr && cmd != "executa" && cmd != "fim") {
        ui.mostrarMensagem("Erro: O comando 'jardim <linhas> <colunas>' deve ser executado primeiro.");
    }
    else if (cmd == "avanca") {
        processaComandoAvanca(iss);
    }
    else if (cmd == "colhe" || cmd == "planta" || cmd == "larga" || cmd == "pega" || cmd == "compra") {
        processaComandosAcao(cmd, iss);
    }
    // Comandos de listagem comecam todos por 'l'
    else if (cmd.rfind('l', 0) == 0) {
        processaComandosListagem(cmd, iss);
    }
    // Comandos de movimento: e(squerda), d(ireita), c(ima), b(aixo)
    else if (cmd == "e" || cmd == "d" || cmd == "c" || cmd == "b") {
        processaComandosMovimento(cmd);
    }
    else if (cmd == "entra" || cmd == "sai") {
        processaComandosEntradaSaida(cmd, iss);
    }
    else if (cmd == "grava" || cmd == "recupera" || cmd == "apaga" || cmd == "executa") {
        processaComandosFicheiro(cmd, iss);
    }
    else if (cmd == "fim") {
        // Termina o loop principal
        aCorrer = false;
        ui.mostrarMensagem("A terminar o simulador. Adeus!");
    }
    else {
        // Comando nao reconhecido
        ui.mostrarMensagem("Erro: Comando desconhecido '" + cmd + "'.");
    }
}

// Processa comando 'jardim <linhas> <colunas>'
// Cria o jardim com dimensoes especificadas
// Valida que jardim ainda nao existe e que dimensoes sao validas
void Simulador::processaComandoJardim(istringstream& iss) {
    // Verifica se jardim ja foi criado anteriormente
    if (jardim != nullptr) {
        ui.mostrarMensagem("Erro: O jardim ja foi criado. Nao pode ser criado novamente.");
        return;
    }

    int lin, col;

    // Tenta ler dois inteiros da linha de comando
    if (iss >> lin && iss >> col) {
        // Valida dimensoes: devem estar entre 1 e 26
        // Limite de 26 permite uso de letras A-Z para coordenadas
        if (lin > 0 && lin <= 26 && col > 0 && col <= 26) {
            // Cria jardim com alocacao dinamica
            jardim = new Jardim(lin, col);
            ui.mostrarMensagem("Jardim de " + to_string(lin) + "x" + to_string(col) + " criado com sucesso.");
        } else {
            ui.mostrarMensagem("Erro: Dimensoes invalidas. As linhas e colunas devem estar entre 1 e 26.");
        }
    } else {
        // Parametros em falta ou nao numericos
        ui.mostrarMensagem("Erro de sintaxe. Uso: jardim <n_linhas> <n_colunas>");
    }
}

// Processa comando 'avanca [n]'
// Avanca n instantes na simulacao (default n=1)
// Valida que n e inteiro positivo
// Reseta flags de controlo de acoes por turno
void Simulador::processaComandoAvanca(istringstream& iss) {
    string token;
    int n = 1;

    if (iss >> token) {
        for (int i = 0; i < static_cast<int>(token.length()); i++) {
            if (!isdigit(token[i])) {
                ui.mostrarMensagem("Erro: O parametro deve ser um numero inteiro positivo.");
                return;
            }
        }
        n = stoi(token);

        if (n <= 0) {
            ui.mostrarMensagem("Erro: O numero de instantes para avancar deve ser positivo.");
            return;
        }
    }

    string extra;
    if (iss >> extra) {
        ui.mostrarMensagem("Aviso: Argumentos extra ignorados para o comando 'avanca'.");
    }

    for (int i = 0; i < n; i++) {
        instante++;

        // Usar ferramenta ativa se jardineiro estiver no jardim
        if (jardineiro.estaNoJardim() && jardineiro.getFerramentaNaMao() != nullptr) {
            int lin = jardineiro.getLinha() - 1;  // Converter para 0-based
            int col = jardineiro.getColuna() - 1;
            jardineiro.usarFerramentaNaMao(jardim->getPosicao(lin, col));
        }


        if (n == 1) {
            ui.mostrarMensagem("Avancou 1 instante.");
        }
    }

    if (n > 1) {
        ui.mostrarMensagem("Avancou " + to_string(n) + " instantes.");
    }

    // Reset usando metodo do jardineiro
    jardineiro.resetarContadoresTurno();
}

// Processa comandos de listagem (lplantas, lplanta, larea, lsolo, lferr)
// Metodo const pois apenas valida sintaxe sem modificar estado
void Simulador::processaComandosListagem(const string& cmd, istringstream& iss) const {
    // Comandos sem parametros adicionais
    if (cmd == "lplantas" || cmd == "larea") {
        string resto;
        if (!(iss >> resto)) {
            ui.mostrarMensagem("Comando " + cmd + " validado.");
        } else {
            ui.mostrarMensagem("Erro de sintaxe. Este comando nao recebe mais parametros que o proprio comando");
        }
    } else if (cmd == "lferr") {
        // Implementar listagem de ferramentas
        string resto;
        if (iss >> resto) {
            ui.mostrarMensagem("Erro de sintaxe. Este comando nao recebe mais parametros que o proprio comando");
            return;
        }

        int numFerr = jardineiro.getNumFerramentas();

        if (numFerr == 0) {
            ui.mostrarMensagem("Jardineiro nao tem ferramentas.");
            return;
        }

        ui.mostrarMensagem("Ferramentas do jardineiro:");

        for (int i = 0; i < numFerr; i++) {
            Ferramenta* f = jardineiro.getFerramentaPorIndice(i);
            string info = "  #" + to_string(f->getNumSerie()) + " - " + f->getNome();

            // Adiciona informacao especifica por tipo
            if (f->getTipo() == 'g') {
                Regador* r = dynamic_cast<Regador*>(f); // NOLINT(modernize-use-auto)
                info += " (Agua: " + to_string(r->getAguaAtual()) + ")";
            } else if (f->getTipo() == 'a') {
                Adubo* a = dynamic_cast<Adubo*>(f); // NOLINT(modernize-use-auto)
                info += " (Quantidade: " + to_string(a->getQuantidadeAtual()) + ")";
            }

            // Indica se esta na mao
            if (f == jardineiro.getFerramentaNaMao()) {
                info += " [NA MAO]";
            }

            ui.mostrarMensagem(info);
        }
    }
    // Comandos com coordenadas: lplanta <l><c>, lsolo <l><c> [n]
    else if (cmd == "lplanta" || cmd == "lsolo") {
        char l_char, c_char;

        // Le dois caracteres representando linha e coluna
        if (!(iss >> l_char >> c_char)) {
            ui.mostrarMensagem("Erro de sintaxe. Uso: " + cmd + " <l><c> [n]");
            return;
        }

        // Converte letras em indices numericos
        // 'a' ou 'A' -> 1, 'b' ou 'B' -> 2, etc
        int linha = tolower(l_char) - 'a' + 1;
        int coluna = tolower(c_char) - 'a' + 1;

        // Verifica se o jardim existe
        if (this->jardim == nullptr) {
            ui.mostrarMensagem("Erro: O jardim ainda nao foi criado.");
            return;
        }

        int maxLin = this->jardim->getLinhas();
        int maxCol = this->jardim->getColunas();

        // Verifica se coordenadas estao dentro dos limites do jardim
        if (linha < 1 || linha > maxLin || coluna < 1 || coluna > maxCol) {
            ui.mostrarMensagem("Erro: Coordenadas fora dos limites do jardim.");
            return;
        }

        // Comando lsolo pode ter parametro opcional [n] para raio
        if (cmd == "lsolo") {
            // Tenta ler o valor opcional <n>
            string restante;
            if (iss >> restante) {
                try {
                    int n = stoi(restante);
                    ui.mostrarMensagem("Comando '" + cmd + " " + string(1, l_char) + string(1, c_char) + " " + to_string(n) + "' validado.");
                } catch (...) {
                    ui.mostrarMensagem("Erro: O parametro <n> deve ser um numero inteiro.");
                }
            } else {
                // Sem numero opcional
                ui.mostrarMensagem("Comando '" + cmd + " " + string(1, l_char) + string(1, c_char) + "' validado.");
            }
        }
        else {
            ui.mostrarMensagem("Comando '" + cmd + " " + string(1, l_char) + string(1, c_char) + "' validado.");
        }
    }
    else {
        ui.mostrarMensagem("Erro: Comando de listagem desconhecido '" + cmd + "'.");
    }
}

// Processa comandos de acao: colhe, planta, larga, pega, compra
// Implementa validacao e execucao de plantacao e colheita
void Simulador::processaComandosAcao(const std::string& cmd, std::istringstream& iss) {
    if (cmd == "colhe" || cmd == "planta") {
        char l_char, c_char;

        if (!(iss >> l_char >> c_char)) {
            ui.mostrarMensagem("Erro de sintaxe. Uso: " + cmd + " <l><c> [tipo_planta]");
            return;
        }

        int linha = tolower(l_char) - 'a';
        int coluna = tolower(c_char) - 'a';

        if (jardim == nullptr) {
            ui.mostrarMensagem("Erro: O jardim ainda nao foi criado.");
            return;
        }

        int maxLin = jardim->getLinhas();
        int maxCol = jardim->getColunas();

        if (linha < 0 || linha >= maxLin || coluna < 0 || coluna >= maxCol) {
            ui.mostrarMensagem("Erro: Coordenadas fora dos limites do jardim.");
            return;
        }

        if (cmd == "planta") {
            // Verificar limite de plantacoes
            if (!jardineiro.podePlantar()) {
                ui.mostrarMensagem("Erro: Limite de plantacoes por turno atingido.");
                return;
            }

            char tipo;
            if (!(iss >> tipo)) {
                ui.mostrarMensagem("Erro de sintaxe. Uso: planta <l><c> <tipo>");
                return;
            }

            tipo = static_cast<char>(tolower(tipo));

            if (jardim->getPosicao(linha, coluna).getPlanta() != nullptr) {
                ui.mostrarMensagem("Erro: Ja existe uma planta nessa posicao.");
                return;
            }

            Planta* novaPlanta = nullptr;

            if (tipo == 'c') {
                novaPlanta = new Cacto();
                ui.mostrarMensagem("Cacto plantado em " + string(1, static_cast<char>(toupper(l_char))) + string(1, static_cast<char>(toupper(c_char))) + ".");
            } else if (tipo == 'r') {
                novaPlanta = new Roseira();
                ui.mostrarMensagem("Roseira plantada em " + string(1, static_cast<char>(toupper(l_char))) + string(1, static_cast<char>(toupper(c_char))) + ".");
            } else if (tipo == 'e') {
                novaPlanta = new ErvaDaninha();
                ui.mostrarMensagem("Erva daninha plantada em " + string(1, static_cast<char>(toupper(l_char))) + string(1, static_cast<char>(toupper(c_char))) + ".");
            } else if (tipo == 'x') {
                novaPlanta = new Exotica();
                ui.mostrarMensagem("Planta exotica plantada em " + string(1, static_cast<char>(toupper(l_char))) + string(1, static_cast<char>(toupper(c_char))) + ".");
            } else {
                ui.mostrarMensagem("Erro: Tipo de planta nao existente.");
                return;
            }

            jardim->getPosicao(linha, coluna).setPlanta(novaPlanta);


            jardineiro.incrementarPlantacoes();

        } else { // colhe
            //Verificar limite de colheitas
            if (!jardineiro.podeColher()) {
                ui.mostrarMensagem("Erro: Limite de colheitas por turno atingido.");
                return;
            }

            if (jardim->getPosicao(linha, coluna).getPlanta() == nullptr) {
                ui.mostrarMensagem("Erro: Nao ha planta nessa posicao para colher.");
                return;
            }

            jardim->getPosicao(linha, coluna).setPlanta(nullptr);
            ui.mostrarMensagem("Planta colhida em " + string(1, static_cast<char>(toupper(l_char))) + string(1, static_cast<char>(toupper(c_char))) + ".");

            //Incrementar contador
            jardineiro.incrementarColheitas();
        }

    } else if (cmd == "larga") {
        // Implementar comando larga
        if (jardineiro.getFerramentaNaMao() == nullptr) {
            ui.mostrarMensagem("Erro: Jardineiro nao tem ferramenta na mao.");
        } else {
            jardineiro.largarFerramenta();
            ui.mostrarMensagem("Ferramenta largada.");
        }

    } else if (cmd == "pega") {
        //Implementar comando pega
        int n;
        if (!(iss >> n)) {
            ui.mostrarMensagem("Erro de sintaxe. Uso: pega <n_serie>");
            return;
        }

        if (jardineiro.pegarFerramenta(n)) {
            ui.mostrarMensagem("Ferramenta #" + to_string(n) + " colocada na mao.");
        } else {
            ui.mostrarMensagem("Erro: Ferramenta com numero de serie " + to_string(n) + " nao encontrada.");
        }

    } else if (cmd == "compra") {
        // Implementar comando compra
        char tipo;
        if (!(iss >> tipo)) {
            ui.mostrarMensagem("Erro de sintaxe. Uso: compra <tipo_ferramenta>");
            return;
        }

        tipo = static_cast<char>(tolower(tipo));
        Ferramenta* novaFerramenta = nullptr;

        if (tipo == 'g') {
            novaFerramenta = new Regador();
            ui.mostrarMensagem("Regador comprado (serie #" + to_string(novaFerramenta->getNumSerie()) + ").");
        } else if (tipo == 'a') {
            novaFerramenta = new Adubo();
            ui.mostrarMensagem("Adubo comprado (serie #" + to_string(novaFerramenta->getNumSerie()) + ").");
        } else if (tipo == 't') {
            novaFerramenta = new Tesoura();
            ui.mostrarMensagem("Tesoura comprada (serie #" + to_string(novaFerramenta->getNumSerie()) + ").");
        } else if (tipo == 'z') {
            novaFerramenta = new FerramentaZ();
            ui.mostrarMensagem("FerramentaZ comprada (serie #" + to_string(novaFerramenta->getNumSerie()) + ").");
        } else {
            ui.mostrarMensagem("Erro: Tipo de ferramenta invalido.");
            return;
        }

        jardineiro.adicionarFerramenta(novaFerramenta);
    }
}

// Processa comandos de movimento: e, d, c, b
// Move jardineiro uma posicao na direcao especificada
// Valida limites do jardim
void Simulador::processaComandosMovimento(const string& cmd) {
    if (jardim == nullptr) {
        ui.mostrarMensagem("Erro: O jardim ainda nao foi criado.");
        return;
    }

    // Verificar limite de movimentos
    if (!jardineiro.podeMoverse()) {
        ui.mostrarMensagem("Erro: Limite de movimentos por turno atingido.");
        return;
    }

    int maxLin = jardim->getLinhas();
    int maxCol = jardim->getColunas();
    string direcao;

    // Se jardineiro estiver fora, primeiro movimento coloca em A1
    if (!jardineiro.estaNoJardim()) {
        jardineiro.setPosicao(1, 1);
        jardineiro.incrementarMovimentos();
        ui.mostrarMensagem("Jardineiro entrou no jardim na posicao A1.");
        return;
    }

    int novaLinha = jardineiro.getLinha();
    int novaColuna = jardineiro.getColuna();

    if (cmd == "c") {
        if (novaLinha > 1) novaLinha--;
        direcao = "cima";
    }
    else if (cmd == "b") {
        if (novaLinha < maxLin) novaLinha++;
        direcao = "baixo";
    }
    else if (cmd == "e") {
        if (novaColuna > 1) novaColuna--;
        direcao = "esquerda";
    }
    else if (cmd == "d") {
        if (novaColuna < maxCol) novaColuna++;
        direcao = "direita";
    }
    else {
        ui.mostrarMensagem("Erro: Comando de movimento invalido.");
        return;
    }

    //Atualizar posicao e incrementar contador
    jardineiro.setPosicao(novaLinha, novaColuna);
    jardineiro.incrementarMovimentos();

    ui.mostrarMensagem("Jardineiro moveu-se para " + direcao + ".");
}

// Processa comandos entra e sai
// Controla entrada e saida do jardineiro do jardim
// Implementa restricao de uma entrada e uma saida por turno
void Simulador::processaComandosEntradaSaida(const string& cmd, istringstream& iss) {
    if (cmd == "sai") {
        // Usar metodos do jardineiro
        if (!jardineiro.estaNoJardim()) {
            ui.mostrarMensagem("Erro: O jardineiro ja esta fora do jardim.");
        } else if (!jardineiro.podeSair()) {
            ui.mostrarMensagem("Erro: O jardineiro so pode sair uma vez por turno.");
        } else {
            jardineiro.sairDoJardim();
            jardineiro.marcarSaida();
            ui.mostrarMensagem("Jardineiro saiu do jardim.");
        }

    } else if (cmd == "entra") {
        if (jardim == nullptr) {
            ui.mostrarMensagem("Erro: O jardim ainda nao foi criado.");
            return;
        }

        char l_char, c_char;
        if (!(iss >> l_char >> c_char)) {
            ui.mostrarMensagem("Erro de sintaxe. Uso: entra <l><c>");
            return;
        }

        int linha = tolower(l_char) - 'a' + 1;
        int coluna = tolower(c_char) - 'a' + 1;

        int maxLin = jardim->getLinhas();
        int maxCol = jardim->getColunas();

        if (linha < 1 || linha > maxLin || coluna < 1 || coluna > maxCol) {
            ui.mostrarMensagem("Erro: Coordenadas fora dos limites do jardim.");
            return;
        }

        // Verificar limite de entradas
        if (!jardineiro.podeEntrar()) {
            ui.mostrarMensagem("Erro: O jardineiro so pode entrar uma vez por turno.");
        } else {
            jardineiro.setPosicao(linha, coluna);
            jardineiro.marcarEntrada();
            ui.mostrarMensagem("Jardineiro entrou no jardim em " + string(1, static_cast<char>(toupper(l_char))) + string(1, static_cast<char>(toupper(c_char))) + ".");
        }
    }
}

// Processa comandos de ficheiro: grava, recupera, apaga, executa
// Apenas valida sintaxe
void Simulador::processaComandosFicheiro(const string& cmd, istringstream& iss) const {
    string nome;
    if (iss >> nome) {
        ui.mostrarMensagem("Comando '" + cmd + " " + nome + "' validado.");
    } else {
        ui.mostrarMensagem("Erro de sintaxe. Uso: " + cmd + " <nome>");
    }
}