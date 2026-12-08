#include "GerenciadorTreino.hpp"
#include <stdexcept>

GerenciadorTreino::GerenciadorTreino() {}

void GerenciadorTreino::cadastrarExercicio(const Exercicio& ex) {
    std::pair<std::set<Exercicio>::iterator, bool> resultado = catalogo.insert(ex);
    if (!resultado.second) {
        throw std::invalid_argument("Ja existe um exercicio cadastrado com este nome.");
    }
}

Exercicio GerenciadorTreino::buscarExercicio(const std::string& nome) const {
    if (nome.empty() || nome.find(';') != std::string::npos) {
        throw std::invalid_argument("Exercicio nao encontrado no catalogo.");
    }
    Exercicio chave(nome, "_");
    std::set<Exercicio>::const_iterator it = catalogo.find(chave);
    if (it == catalogo.end()) {
        throw std::invalid_argument("Exercicio nao encontrado no catalogo.");
    }
    return *it;
}

const std::set<Exercicio>& GerenciadorTreino::getCatalogo() const {
    return catalogo;
}

void GerenciadorTreino::configurarRotina(const std::string& dia, const std::string& divisao) {
    if (dia.empty() || divisao.empty()) {
        throw std::invalid_argument("Dia da semana e divisao de treino nao podem ser vazios.");
    }
    if (dia.find(';') != std::string::npos || divisao.find(';') != std::string::npos) {
        throw std::invalid_argument("Dia da semana e divisao de treino nao podem conter ';'.");
    }
    rotinaSemanal[dia] = divisao;
}

std::string GerenciadorTreino::getDivisaoDia(const std::string& dia) const {
    std::map<std::string, std::string>::const_iterator it = rotinaSemanal.find(dia);
    if (it != rotinaSemanal.end()) {
        return it->second;
    }
    return "";
}

const std::map<std::string, std::string>& GerenciadorTreino::getRotinaSemanal() const {
    return rotinaSemanal;
}

void GerenciadorTreino::registrarTreino(const TreinoDia& treino) {
    historico.push_back(treino);
}

const std::vector<TreinoDia>& GerenciadorTreino::getHistorico() const {
    return historico;
}

std::vector<TreinoDia> GerenciadorTreino::buscarHistoricoPorDia(const std::string& dia) const {
    std::vector<TreinoDia> filtrados;
    for (size_t i = 0; i < historico.size(); ++i) {
        if (historico[i].getDiaSemana() == dia) {
            filtrados.push_back(historico[i]);
        }
    }
    return filtrados;
}
