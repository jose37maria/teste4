#ifndef TP_2526_FERRAMENTA_H
#define TP_2526_FERRAMENTA_H

// Forward declaration para evitar dependencia circular
class Posicao;

// Classe abstrata Ferramenta
// Representa comportamento generico de qualquer ferramenta
// Serve como PAI para Regador, Adubo, Tesoura e FerramentaZ
// Cada ferramenta tem numero de serie unico
class Ferramenta {
protected:
    // Numero de serie unico da ferramenta
    // Atribuido automaticamente na criacao
    int numSerie;

    // Contador static para gerar numeros de serie
    // Incrementado a cada nova ferramenta criada
    // Partilhado por todas as instancias
    static int proximoNumero;

public:
    // Construtor: Atribui numero de serie unico
    Ferramenta();

    // Destrutor virtual para permitir destruicao polimorfica
    virtual ~Ferramenta() = default;

    // Retorna caracter identificador do tipo
    // 'g' regador, 'a' adubo, 't' tesoura, 'z' ferramentaZ
    [[nodiscard]] virtual char getTipo() const = 0;

    // Usa ferramenta na posicao especificada
    // Modifica solo ou plantas conforme tipo
    // Retorna true se usada com sucesso, false se esgotada
    virtual bool usar(Posicao& pos) = 0;

    // Verifica se ferramenta ainda e utilizavel
    // Retorna false se esgotada (regador vazio, adubo acabado)
    [[nodiscard]] virtual bool estaDisponivel() const = 0;

    // Retorna nome da ferramenta para apresentacao
    [[nodiscard]] virtual const char* getNome() const = 0;

    // Getter para numero de serie
    [[nodiscard]] int getNumSerie() const;
};

#endif //TP_2526_FERRAMENTA_H