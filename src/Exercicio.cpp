#include "Exercicio.hpp"
#include <stdexcept>

Exercicio::Exercicio(const std::string& nome, const std::string& grupoMuscular)
    : nome(nome), grupoMuscular(grupoMuscular) {
    if (nome.empty() || grupoMuscular.empty()) {
        throw std::invalid_argument("Nome do exercicio e grupo muscular nao podem ser vazios.");
    }
    if (nome.find(';') != std::string::npos || grupoMuscular.find(';') != std::string::npos) {
        throw std::invalid_argument("Nome do exercicio e grupo muscular nao podem conter ';'.");
    }
}

std::string Exercicio::getNome() const {
    return nome;
}

std::string Exercicio::getGrupoMuscular() const {
    return grupoMuscular;
}

bool Exercicio::operator<(const Exercicio& outro) const {
    return nome < outro.nome;
}

bool Exercicio::operator==(const Exercicio& outro) const {
    return nome == outro.nome;
}
