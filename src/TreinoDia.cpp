#include "TreinoDia.hpp"
#include <stdexcept>

TreinoDia::TreinoDia(const std::string& diaSemana, const std::string& nomeTreino)
    : diaSemana(diaSemana), nomeTreino(nomeTreino) {
    if (diaSemana.empty() || nomeTreino.empty()) {
        throw std::invalid_argument("Dia da semana e nome do treino nao podem ser vazios.");
    }
    if (diaSemana.find(';') != std::string::npos || nomeTreino.find(';') != std::string::npos) {
        throw std::invalid_argument("Dia da semana e nome do treino nao podem conter ';'.");
    }
}

void TreinoDia::adicionarRegistro(const RegistroExercicio& reg) {
    exerciciosRealizados.push_back(reg);
}

std::string TreinoDia::getDiaSemana() const {
    return diaSemana;
}

std::string TreinoDia::getNomeTreino() const {
    return nomeTreino;
}

const std::vector<RegistroExercicio>& TreinoDia::getExerciciosRealizados() const {
    return exerciciosRealizados;
}
