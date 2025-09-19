# Caixeiro Viajante com Grafo Ponderado 🚀

> Projeto acadêmico em C resolvendo o clássico problema do Caixeiro Viajante (TSP) com grafos ponderados e lista de adjacência feita do zero. Ideal para demonstrar domínio em estruturas de dados, algoritmos e programação de baixo nível.


## ✨ Sobre o Projeto

O objetivo é encontrar o menor caminho que percorre todas as cidades de um grafo e retorna ao ponto de origem, minimizando o custo total. Toda a estrutura de grafo (lista de adjacência) foi construída manualmente, sem uso de bibliotecas externas, reforçando o aprendizado prático de Estruturas de Dados.

## 🗂️ Estrutura do Projeto

- `GrafoPonderado.c` / `GrafoPonderado.h`: Estruturas e funções do grafo ponderado (lista de adjacência manual).
- `main.c`: Execução dos algoritmos e interação com o usuário.
- `Makefile`: Compilação facilitada.
- `tests/`: Casos de teste automatizados.
- `corretor.py`: Script para rodar e validar os testes.

## ⚙️ Como Compilar

Na raiz do projeto, execute:

```bash
make
```

## ▶️ Como Executar

Após compilar, rode o programa principal:

```bash
./exe < tests/teste1.in
```


Troque `teste1.in` por qualquer outro teste da pasta `tests/` para experimentar diferentes cenários.

Se quiser exibir o tempo de execução, basta passar o argumento `tempo` após o nome do executável:

```bash
./exe tempo < tests/teste1.in
```

Quando essa opção for usada, o tempo aparecerá em um quadro colorido ao final da execução.

## 🧪 Testes Automatizados

Para validar o funcionamento, execute todos os testes automaticamente:

```bash
python3 corretor.py
```

O script executa todos os casos de teste e compara as saídas, facilitando a verificação da corretude do algoritmo.

## 👩‍💻 Autoria & Diferenciais

- Lista de adjacência e toda a lógica do grafo implementadas individualmente por **Juliana** na disciplina Estrutura de Dados 1.
- Sem uso de bibliotecas externas para grafos: toda a estrutura foi feita "na unha".
- Projeto ideal para demonstrar domínio em algoritmos, manipulação de ponteiros, estruturas dinâmicas e lógica de programação.

## 📚 Aprendizados

- Implementação manual de listas de adjacência
- Manipulação de ponteiros e memória dinâmica em C
- Algoritmos de busca e otimização (TSP)
- Testes automatizados e uso de Makefile

---

## 📝 Licença

Projeto desenvolvido para fins educacionais.