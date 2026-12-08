#include "Arquivo.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

Arquivo::Arquivo(const std::string& nomeArquivo)
    : nomeArquivo(nomeArquivo) {}

void Arquivo::salvar(const GerenciadorTreino& gerenciador) const {
    std::ofstream saida(nomeArquivo.c_str());
    if (!saida.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo para escrita: " + nomeArquivo);
    }

    const std::set<Exercicio>& catalogo = gerenciador.getCatalogo();
    for (std::set<Exercicio>::const_iterator it = catalogo.begin(); it != catalogo.end(); ++it) {
        saida << "EXERCICIO;" << it->getNome() << ";" << it->getGrupoMuscular() << "\n";
    }

    const std::map<std::string, std::string>& rotina = gerenciador.getRotinaSemanal();
    for (std::map<std::string, std::string>::const_iterator it = rotina.begin(); it != rotina.end(); ++it) {
        saida << "ROTINA;" << it->first << ";" << it->second << "\n";
    }

    const std::vector<TreinoDia>& historico = gerenciador.getHistorico();
    for (size_t t = 0; t < historico.size(); ++t) {
        saida << "TREINO;" << historico[t].getDiaSemana() << ";" << historico[t].getNomeTreino() << "\n";

        const std::vector<RegistroExercicio>& registros = historico[t].getExerciciosRealizados();
        for (size_t r = 0; r < registros.size(); ++r) {
            std::string nomeEx = registros[r].getExercicio().getNome();
            const std::vector<Serie>& series = registros[r].getSeries();
            for (size_t s = 0; s < series.size(); ++s) {
                saida << "SERIE;" << nomeEx << ";"
                      << series[s].getNumero() << ";"
                      << series[s].getCarga() << ";"
                      << series[s].getRepeticoes() << "\n";
            }
        }
    }
}

void Arquivo::carregar(GerenciadorTreino& gerenciador) const {
    std::ifstream entrada(nomeArquivo.c_str());
    if (!entrada.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo: " + nomeArquivo);
    }

    std::string linha;
    bool temTreinoAtual = false;
    TreinoDia treinoAtual("temp", "temp");
    bool temRegistroAtual = false;
    RegistroExercicio registroAtual(Exercicio("temp", "temp"));

    while (std::getline(entrada, linha)) {
        if (!linha.empty() && linha[linha.size() - 1] == '\r') {
            linha.erase(linha.size() - 1);
        }
        if (linha.empty()) {
            continue;
        }

        std::stringstream ss(linha);
        std::vector<std::string> campos;
        std::string campo;
        while (std::getline(ss, campo, ';')) {
            campos.push_back(campo);
        }

        if (campos.empty()) {
            continue;
        }

        if (campos[0] == "EXERCICIO") {
            if (campos.size() != 3) {
                throw std::runtime_error("Linha de exercicio invalida no arquivo.");
            }
            gerenciador.cadastrarExercicio(Exercicio(campos[1], campos[2]));
        } else if (campos[0] == "ROTINA") {
            if (campos.size() != 3) {
                throw std::runtime_error("Linha de rotina invalida no arquivo.");
            }
            gerenciador.configurarRotina(campos[1], campos[2]);
        } else if (campos[0] == "TREINO") {
            if (campos.size() != 3) {
                throw std::runtime_error("Linha de treino invalida no arquivo.");
            }
            if (temTreinoAtual) {
                if (temRegistroAtual) {
                    treinoAtual.adicionarRegistro(registroAtual);
                    temRegistroAtual = false;
                }
                gerenciador.registrarTreino(treinoAtual);
            }
            treinoAtual = TreinoDia(campos[1], campos[2]);
            temTreinoAtual = true;
        } else if (campos[0] == "SERIE") {
            if (campos.size() != 5 || !temTreinoAtual) {
                throw std::runtime_error("Linha de serie invalida no arquivo.");
            }
            Exercicio ex = gerenciador.buscarExercicio(campos[1]);
            int numero = std::stoi(campos[2]);
            double carga = std::stod(campos[3]);
            int repeticoes = std::stoi(campos[4]);
            Serie serie(numero, carga, repeticoes);

            if (temRegistroAtual && registroAtual.getExercicio() == ex) {
                registroAtual.adicionarSerie(serie);
            } else {
                if (temRegistroAtual) {
                    treinoAtual.adicionarRegistro(registroAtual);
                }
                registroAtual = RegistroExercicio(ex);
                registroAtual.adicionarSerie(serie);
                temRegistroAtual = true;
            }
        } else {
            throw std::runtime_error("Tipo de registro desconhecido no arquivo: " + campos[0]);
        }
    }

    if (temTreinoAtual) {
        if (temRegistroAtual) {
            treinoAtual.adicionarRegistro(registroAtual);
        }
        gerenciador.registrarTreino(treinoAtual);
    }
}
