#ifndef ARQUIVO_HPP
#define ARQUIVO_HPP

#include <string>
#include "GerenciadorTreino.hpp"

class Arquivo {
private:
    std::string nomeArquivo;

public:
    Arquivo(const std::string& nomeArquivo = "dados.txt");

    void salvar(const GerenciadorTreino& gerenciador) const;
    void carregar(GerenciadorTreino& gerenciador) const;
};

#endif
