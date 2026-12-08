# Sistema de Registro de Treinos (FitControl)

## Como Compilar
Para compilar o projeto em C++11, utilize o seguinte comando no terminal:
```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o fit_control
```

## Como Executar os Exemplos
Você pode rodar os cenários de teste presentes na pasta `exemplos/` usando o redirecionamento de entrada padrão (`<`):

- **Linux / macOS:**
  ```bash
  ./fit_control < exemplos/cenario1.txt
  ```

- **PowerShell (Windows):**
  ```powershell
  Get-Content exemplos\cenario1.txt | .\fit_control
  ```

- **Prompt de Comando (CMD - Windows):**
  ```cmd
  fit_control.exe < exemplos\cenario1.txt
  ```

### Cenários disponíveis:
- **`cenario1.txt`:** Fluxo introdutório — cadastro simples de exercício ("Supino Reto"), definição de rotina ("Push"), registro de 2 séries, consulta de histórico e evolução.
- **`cenario2.txt`:** Treino completo de pernas ("Legs") — cadastro de 5 exercícios, registro de treino com 3 exercícios simultâneos (8 séries no total), histórico e recorde no agachamento.
- **`cenario3.txt`:** Progressão de cargas na mesma semana — múltiplos treinos de "Push" registrando aumento de carga no Supino Inclinado com halteres e verificação do histórico e ordenação das cargas.
- **`cenario4.txt`:** Teste de robustez e tratamento de erros — tenta cadastrar exercício repetido, buscar exercício inexistente, digita texto ("abc", "xyz") e números negativos onde o programa exige números válidos, verificando a recuperação do buffer.
- **`cenario5.txt`:** Semana completa de treinos ("Pull") — configuração de rotina para segunda, quarta e sexta com múltiplos exercícios, volume de séries, filtros de histórico por dia específico e recordes pessoais.
- **`cenario6_entradas_invalidas.txt`:** Teste de entradas inválidas com exceções — digita textos (`abc`, `12abc`, `15kg`, `dez`), números negativos, caractere `;` no nome do exercício, cadastro duplicado e opção inválida no histórico, garantindo que o programa trata tudo sem encerrar.
- **`cenario7_sem_arquivo.txt`:** Execução sem arquivo de dados (`dados.txt`) — verifica que o sistema inicia vazio, trata consultas sem registros, cadastra dados novos e salva no arquivo ao sair.

---

## Onde uso a STL

O projeto faz uso direto de vários containers e algoritmos da biblioteca padrão do C++ (STL), com escolhas alinhadas às necessidades de cada entidade:

1. **`std::set<Exercicio>` (em `GerenciadorTreino`)**:
   - **Onde é usado:** No atributo `catalogo` da classe `GerenciadorTreino`.
   - **Por que foi usado:** O catálogo de exercícios exige que não haja nomes duplicados e mantém uma ordenação alfabética natural. O `std::set` garante unicidade na inserção (`insert().second`) e busca em tempo logarítmico `O(log N)` utilizando o `operator<` implementado na classe `Exercicio`.

2. **`std::map<std::string, std::string>` (em `GerenciadorTreino`)**:
   - **Onde é usado:** No atributo `rotinaSemanal` da classe `GerenciadorTreino`.
   - **Por que foi usado:** Associa uma chave única (o dia da semana, como `"segunda"`, `"terca"`) ao seu respectivo valor (a divisão de treino, como `"Pull"`, `"Push"`). Isso permite consultar de forma imediata e flexível qual treino está planejado para determinado dia.

3. **`std::vector` (em `RegistroExercicio`, `TreinoDia` e `GerenciadorTreino`)**:
   - **`std::vector<Serie>` em `RegistroExercicio`:** Armazena a sequência cronológica de séries realizadas dentro de um exercício. O vetor é ideal aqui por garantir acesso contíguo em memória e inserção eficiente ao final com `push_back`.
   - **`std::vector<RegistroExercicio>` em `TreinoDia`:** Guarda a lista ordenada de exercícios praticados no dia.
   - **`std::vector<TreinoDia>` em `GerenciadorTreino`:** Guarda o histórico geral de todas as sessões de treino registradas no sistema.
   - **`std::vector<double>` em `Interface::menuVerEvolucao`:** Coleta todas as cargas máximas registradas de um exercício para que possam ser ordenadas.

4. **Algoritmos da STL (`<algorithm>`)**:
   - **`std::sort` (em `Interface::menuVerEvolucao`):** Utilizado para ordenar a lista de cargas máximas registradas de um exercício específico, facilitando a visualização da progressão e a obtenção do recorde pessoal (`cargas.back()`).

---

## Como usei a IA

O desenvolvimento do FitControl com auxílio da IA foi conduzido de forma modular e incremental, dividindo o projeto em etapas bem delimitadas:

1. **Planejamento Inicial (`PLANO.md`):**
   - Antes de iniciar a codificação, foram analisados os requisitos de `DESCRICAO.md` e as diretrizes de desenvolvimento.
   - A IA propôs o detalhamento das classes, quais containers da STL seriam utilizados e justificou cada escolha, dividindo a implementação em 4 etapas testáveis.

2. **Etapa 1 - Modelos Básicos (`Serie` e `Exercicio`):**
   - Implementação das classes fundamentais em `include/` e `src/`.
   - Criação de testes unitários na `main.cpp` para validar carga $\ge 0$, repetições $> 0$ e os operadores de comparação (`operator<` e `operator==`).

3. **Etapa 2 - Composição de Séries e Treinos (`RegistroExercicio` e `TreinoDia`):**
   - Criação das classes que usam `std::vector` para agrupar séries e exercícios de um treino.
   - Validação via asserções na `main.cpp` do cálculo de carga máxima e integridade dos vetores.

4. **Etapa 3 - Lógica de Negócio (`GerenciadorTreino`):**
   - Implementação do catálogo com `std::set` (garantindo unicidade e rejeitando duplicatas) e da rotina semanal com `std::map`.
   - Isolamento completo das regras de negócio, sem uso de `std::cin` ou `std::cout` nas classes internas.

5. **Etapa 4 - Interface em Linha de Comando (`Interface`):**
   - Implementação da classe `Interface` centralizando toda a interação em texto, menus e validação de falhas de buffer (`cin.clear()` e `cin.ignore()`).
   - Simulação completa do fluxo do programa para confirmar o funcionamento ponta a ponta.

---

## Evolução

### Arquivo
- O que pedi à IA: Pedi para criar uma classe própria (`Arquivo`) responsável por salvar os dados ao sair e carregar ao iniciar a partir de `dados.txt`, usando um registro por linha separado por `;` e guardando apenas o nome do exercício nas séries (sem duplicar o grupo muscular), além de colocar `dados.txt` no `.gitignore`.
- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio diferente?): Ela criou `include/Arquivo.hpp` e `src/Arquivo.cpp` separados das outras classes, com os métodos `salvar` e `carregar`, usando prefixos (`EXERCICIO`, `ROTINA`, `TREINO`, `SERIE`) separados por `;`. Quando `dados.txt` não existe, `carregar` lança `std::runtime_error` e a `Interface` captura o aviso para iniciar o sistema vazio. Conferi também que nas linhas `SERIE` só o nome do exercício é gravado e na leitura ele é buscado de volta no catálogo.

### Exceções
- O que pedi à IA: Pedi para substituir retornos `bool` e validações silenciosas nas classes de negócio por exceções (`std::invalid_argument` e `std::runtime_error`), mantendo os `try`/`catch (const std::exception& e)` apenas na `Interface`, e usando `std::stoi`/`std::stod` para que texto onde se espera número nunca derrube o programa.
- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê): As classes `GerenciadorTreino` (`cadastrarExercicio`, `buscarExercicio`, `configurarRotina`), `Exercicio`, `TreinoDia`, `Serie` e `Arquivo` lançam `std::invalid_argument` ou `std::runtime_error`. Todos os blocos `try`/`catch` ficaram em `Interface.cpp` (nos menus, no carregamento/salvamento de arquivo e em `lerInteiro`/`lerDouble`), mostrando mensagens claras com `e.what()` ou pedindo a entrada novamente sem encerrar o programa.

### Revisão
- O que a IA apontou, e os dois problemas que corrigi: Na revisão, foram apontados problemas como: (1) entradas mistas como `12abc` sendo aceitas parcialmente por `std::cin >> valor` e loop infinito em caso de `EOF` (fim da entrada) em `Interface.cpp`; (2) opção inválida no `menuConsultarHistorico` caindo no `else` como se fosse filtro por dia; e (3) risco de quebrar o formato do arquivo caso o usuário digitasse `;` em nomes de exercícios ou rotinas. Corrigi a leitura numérica com `std::getline` + `std::stoi`/`std::stod` verificando `pos == linha.size()` e tratando `EOF`, validei explicitamente as opções `1` e `2` em `menuConsultarHistorico` e passei a rejeitar `;` nos construtores e na configuração de rotina.
- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só acertou, uma coisa que ela errou): A revisão sugeriu também impedir que `menuRegistrarTreino` ficasse repetindo a pergunta quando o usuário digita um exercício inexistente (com `--i; continue;`), voltando direto ao menu. Preferi manter o comportamento de pedir o exercício novamente para não quebrar o fluxo já esperado nos cenários de teste anteriores (como o `cenario4.txt`).
