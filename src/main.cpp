#include "GerenciadorTreino.hpp"
#include "Arquivo.hpp"
#include "Interface.hpp"

int main() {
    GerenciadorTreino gerenciador;
    Arquivo arquivo("dados.txt");
    Interface interface(gerenciador, arquivo);
    interface.executar();
    return 0;
}
