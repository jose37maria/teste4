#ifndef INTERFACE_H
#define INTERFACE_H

#include <string>
#include "Jardim.h"

using namespace std;
// A classe Interface é responsável por toda a interação com o utilizador, incluindo a apresentação do jardim,
// mensagens e a leitura de comandos.
class Interface {

public:
      void desenhaBoasVindas()  ;  //
      void desenhaJardim(const Jardim* jardim, int jardineiroLinha, int jardineiroColuna, int instante);
      string obterComando() ;
      void mostrarMensagem(const string& msg) const;
};

#endif // INTERFACE_H
