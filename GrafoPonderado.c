#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "GrafoPonderado.h"

// Função para criar e inicializar uma nova Lista de Adjacência
ListaAdjacencia* criarLista() {
    ListaAdjacencia* novaLista = (ListaAdjacencia*)malloc(sizeof(ListaAdjacencia));
    novaLista->cabeca = NULL;  // Inicializa a cabeça da lista como NULL
    return novaLista;
}

// Função para inserir uma aresta na Lista de Adjacência
void insereAresta(ListaAdjacencia* lista, int destino, int peso) {
    NoLista* novoNo = (NoLista*)malloc(sizeof(NoLista));
    novoNo->destino = destino;  // Define o destino da aresta
    novoNo->peso = peso;        // Define o peso da aresta
    novoNo->proximo = NULL;     // Inicializa o próximo nó como NULL

    // Verifica se a lista está vazia
    if (lista->cabeca == NULL) {
        lista->cabeca = novoNo; // Se vazia, o novo nó se torna a cabeça da lista
    } else {
        NoLista* atual = lista->cabeca;
        while (atual->proximo != NULL) {    // Percorre a lista até encontrar o último nó
            atual = atual->proximo;
        }
        atual->proximo = novoNo;    // Adiciona o novo nó ao final da lista
    }
}

// Função para obter o peso da aresta entre duas cidades
int pesoDaAresta(GrafoPonderado *grafo, int cidadeOrigem, int cidadeDestino) {
    NoLista* atual = grafo->listasAdj[cidadeOrigem].cabeca;

    // Percorre a lista de adjacência da cidade de origem
    while (atual != NULL) {
        if (atual->destino == cidadeDestino) {  // Verifica se o destino da aresta é a cidade de destino desejada
            return atual->peso; // Retorna o peso da aresta
        }
        atual = atual->proximo;
    }
    // Se não encontrar a aresta, retorna um valor indicando que não há aresta entre as cidades
    return INT_MAX; // ou outro valor que você escolher para indicar que não há aresta
}

GrafoPonderado *alocarGrafo(int numCidades) {
    // Aloca espaço para a estrutura do grafo.
    GrafoPonderado *grafo = (GrafoPonderado *)malloc(sizeof(GrafoPonderado));
    grafo->numCidades = numCidades;
    
    // Aloca espaço para a matriz de adjacência.
    grafo->listasAdj = (ListaAdjacencia *)malloc(numCidades * sizeof(ListaAdjacencia));
    for (int i = 0; i < numCidades; i++) {
        grafo->listasAdj[i].cabeca = NULL;
    }
    
    return grafo;
}

void desalocarGrafo(GrafoPonderado *grafo) {
    // Libera a memória alocada para as listas de adjacências
    for (int i = 0; i < grafo->numCidades; i++) {
        NoLista* atual = grafo->listasAdj[i].cabeca;
        while (atual != NULL) {
            NoLista* temp = atual;
            atual = atual->proximo;
            free(temp);
        }
    }
    // Libera a memória alocada para a estrutura do grafo
    free(grafo->listasAdj);
    free(grafo);
}

void leGrafo(GrafoPonderado *grafo) {
    int cidadeOrigem, cidadeDestino, distanciaCity;
    
    // Lê as informações da matriz de adjacência.
    for (int i = 0; i < grafo->numCidades; i++) {
        for (int j = 0; j < grafo->numCidades; j++) {
            scanf("%d %d %d", &cidadeOrigem, &cidadeDestino, &distanciaCity);
            // Insere a aresta na lista de adjacência da cidade de origem
            insereAresta(&(grafo->listasAdj[cidadeOrigem]), cidadeDestino, distanciaCity);        
        }
    }
}

// Função para trocar dois nós em um array
void trocaNos(NoLista *a, NoLista *b) {
    NoLista temp = *a;
    *a = *b;
    *b = temp;
}

// Função para encontrar o índice do menor destino em um array
int encontraMenorDestino(NoLista arrayNos[], int inicio, int fim) {
    int indiceMenor = inicio;

    // Percorre o array de nós para encontrar o menor destino
    for (int i = inicio + 1; i <= fim; i++) {
        if ((arrayNos[i].peso < arrayNos[indiceMenor].peso) > 0){   // Compara os pesos e destinos dos nós   
            indiceMenor = i;    // Atualiza o índice do menor destino
        } else if((arrayNos[i].peso == arrayNos[indiceMenor].peso && arrayNos[i].destino < arrayNos[indiceMenor].destino) > 0){ // Compara os pesos e destinos dos nós
            indiceMenor = i;    // Atualiza o índice do menor destino
        }
    }
    return indiceMenor;
}

// Função para realizar a ordenação usando o algoritmo QuickSort
void quicksort(NoLista arrayNos[], int inicio, int fim) {
    if (inicio < fim) {
        // Encontra o pivô (índice do menor peso)
        int indicePivo = encontraMenorDestino(arrayNos, inicio, fim);

        // Coloca o pivô na posição correta
        trocaNos(&arrayNos[indicePivo], &arrayNos[fim]);

        // Particiona o array e obtém a posição final do pivô
        int indicePivoFinal = inicio;
        for (int i = inicio; i < fim; i++) {
            if (arrayNos[i].peso < arrayNos[fim].peso) {
                trocaNos(&arrayNos[i], &arrayNos[indicePivoFinal]);
                indicePivoFinal++;
            }
        }

        // Coloca o pivô na posição correta
        trocaNos(&arrayNos[indicePivoFinal], &arrayNos[fim]);

        // Recursivamente ordena as partições antes e depois do pivô
        quicksort(arrayNos, inicio, indicePivoFinal - 1);
        quicksort(arrayNos, indicePivoFinal + 1, fim);
    }
}

// Função para ordenar uma lista de adjacências usando o QuickSort
void ordenaLista(ListaAdjacencia *lista) {
    int tamanhoLista = 0;
    NoLista *atual = lista->cabeca;

    // Calcula o tamanho da lista
    while (atual != NULL) {
        tamanhoLista++;
        atual = atual->proximo;
    }

    NoLista *arrayNos = malloc(sizeof(NoLista) * tamanhoLista);
    int i = 0;

    // Copia os nós da lista para um array
    atual = lista->cabeca;
    while (atual != NULL) {
        arrayNos[i++] = *atual;
        atual = atual->proximo;
    }
    
    // Aplica o algoritmo QuickSort
    quicksort(arrayNos, 0, i - 1);

    // Libera a memória dos nós antigos da lista
    atual = lista->cabeca;
    while (atual != NULL) {
        NoLista *temp = atual;
        atual = atual->proximo;
        free(temp);
    }

    // Reconstrói a lista ordenada
    lista->cabeca = NULL;
    for (int j = i - 1; j >= 0; j--) {
        NoLista *novoNo = malloc(sizeof(NoLista));
        novoNo->destino = arrayNos[j].destino;
        novoNo->peso = arrayNos[j].peso;
        novoNo->proximo = lista->cabeca;
        lista->cabeca = novoNo;
    }

    free(arrayNos);
}

// Função para imprimir as listas de adjacências ordenadas usando o QuickSort
void imprimeOrdenado(GrafoPonderado *grafo) {
    // Monta todas as linhas das adjacências e calcula o maior comprimento
    char linhas[grafo->numCidades][512];
    int maxlen = 0;
    for (int i = 0; i < grafo->numCidades; i++) {
        int len = sprintf(linhas[i], "Adjacencias do vertice %d: ", i);
        NoLista* atual = grafo->listasAdj[i].cabeca;
        while (atual != NULL) {
            len += sprintf(linhas[i] + len, "(%d, %d) -> ", atual->destino, atual->peso);
            atual = atual->proximo;
        }
        len += sprintf(linhas[i] + len, "NULL");
        if (len > maxlen) maxlen = len;
    }
    if (maxlen < 30) maxlen = 30;
    // Topo do quadro
    printf("\033[1;34m┌");
    for (int i = 0; i < maxlen; i++) printf("─");
    printf("┐\033[0m\n");
    // Linhas das adjacências
    for (int i = 0; i < grafo->numCidades; i++) {
        int tamLinha = (int)strlen(linhas[i]);
        printf("\033[1;34m│\033[0m %s", linhas[i]);
        for (int j = tamLinha; j < maxlen; j++) printf(" ");
        printf("\033[1;34m│\033[0m\n");
    }
    // Rodapé do quadro
    printf("\033[1;34m└");
    for (int i = 0; i < maxlen; i++) printf("─");
    printf("┘\033[0m\n");
}

// Função auxiliar recursiva para encontrar todas as permutações de cidades e calcular o menor caminho.
void encontraCaminhoRecursivo(GrafoPonderado *grafo, int cidadeAtual, int nivel, int *caminhoAtual, int *caminhoMinimo, int distanciaAtual, int *distanciaMinima, int *visitado) {
    // Condição de parada: todos os vértices foram visitados e há uma aresta de volta para a cidade inicial
    if (nivel == grafo->numCidades && pesoDaAresta(grafo, cidadeAtual, 0) > 0) {
            distanciaAtual += pesoDaAresta(grafo, cidadeAtual, 0);

            // Atualiza o caminho mínimo se a distância atual for menor que a distância mínima registrada até agora
            if ((distanciaAtual < *distanciaMinima)) {
                *distanciaMinima = distanciaAtual;

                // Copia o caminho atual para o caminho mínimo
                for (int i = 0; i < grafo->numCidades; i++) {
                    caminhoMinimo[i] = caminhoAtual[i];
                }
                caminhoMinimo[grafo->numCidades] = 0;   // Adiciona a cidade inicial no final do caminho mínimo
            }
            return;
    }

    // Ordena a lista de adjacência da cidade atual para otimizar a busca
    ordenaLista(&(grafo->listasAdj[cidadeAtual]));

    // Explora os vizinhos da cidade atual
    for (NoLista* vizinho = grafo->listasAdj[cidadeAtual].cabeca; vizinho != NULL; vizinho = vizinho->proximo) {
        int proximaCidade = vizinho->destino;
        if (!visitado[proximaCidade]) { // Verifica se a próxima cidade ainda não foi visitada
            if(pesoDaAresta(grafo, cidadeAtual, proximaCidade) >= 1){   // Verifica se há uma aresta entre as cidades
                visitado[proximaCidade] = 1;
                caminhoAtual[nivel] = proximaCidade;

                // Chama recursivamente a função para explorar o próximo nível do caminho
                encontraCaminhoRecursivo(grafo, proximaCidade, nivel + 1, caminhoAtual, caminhoMinimo, distanciaAtual + vizinho->peso, distanciaMinima, visitado);
                visitado[proximaCidade] = 0;    // Desmarca a cidade como não visitada para explorar outras opções
            }
        }
    }
}

// Função principal para encontrar o caminho mínimo em um grafo ponderado
void encontraCaminho(GrafoPonderado *grafo, int *caminho, int *distancia) {
    int visitado[grafo->numCidades];
    int caminhoAtual[grafo->numCidades + 1];
    int caminhoMinimo[grafo->numCidades + 1];
    *distancia = INT_MAX;

    // Inicializa os arrays de visitados e caminhos
    for (int i = 0; i < grafo->numCidades; i++) {
        visitado[i] = 0;
        caminhoAtual[i] = -1;
        caminhoMinimo[i] = -1;
    }
    visitado[0] = 1;     // Marca a cidade inicial como visitada
    caminhoAtual[0] = 0;    // Inicializa o caminho atual com a cidade inicial

    // Chama a função recursiva para encontrar o caminho mínimo
    encontraCaminhoRecursivo(grafo, 0, 1, caminhoAtual, caminhoMinimo, 0, distancia, visitado);

    // Copia o caminho mínimo encontrado para o array de caminho
    for (int i = 0; i <= grafo->numCidades; i++) {
        caminho[i] = caminhoMinimo[i];
    }
}

// Função para imprimir o caminho mínimo encontrado e a distância total.
void imprimeCaminho(int *caminho, int distancia, int numCidades) {
    // Cor verde para o quadro
    // Calcula o tamanho necessário do quadro de acordo com o conteúdo
    char linha1[256], linha2[128];
    int tam1 = sprintf(linha1, "Melhor caminho: ");
    for (int i = 0; i <= numCidades; i++) {
        tam1 += sprintf(linha1 + tam1, "%d ", caminho[i]);
    }
    int tam2 = sprintf(linha2, "Melhor distancia: %d", distancia);
    int largura = tam1 > tam2 ? tam1 : tam2;
    if (largura < 30) largura = 30;

    // Topo
    printf("\033[1;32m┌");
    for (int i = 0; i < largura; i++) printf("─");
    printf("┐\033[0m\n");
    // Linha do caminho
    printf("\033[1;32m│\033[0m %s", linha1);
    for (int i = tam1; i < largura; i++) printf(" ");
    printf("\033[1;32m│\033[0m\n");
    // Linha da distância
    printf("\033[1;32m│\033[0m %s", linha2);
    for (int i = tam2; i < largura; i++) printf(" ");
    printf("\033[1;32m│\033[0m\n");
    // Rodapé
    printf("\033[1;32m└");
    for (int i = 0; i < largura; i++) printf("─");
    printf("┘\033[0m\n");
}

// Função para imprimir o tempo de execução em um quadro colorido
void imprimeTempo(double tempo) {
    char buffer[64];
    int len = sprintf(buffer, "Tempo de execução: %.6f segundos", tempo);
    int largura = len;
    if (largura < 30) largura = 30;
    printf("\033[1;36m┌");
    for (int i = 0; i < largura; i++) printf("─");
    printf("┐\033[0m\n");
    printf("\033[1;36m│\033[0m %s", buffer);
    for (int i = len; i < largura; i++) printf(" ");
    printf("\033[1;36m│\033[0m\n");
    printf("\033[1;36m└");
    for (int i = 0; i < largura; i++) printf("─");
    printf("┘\033[0m\n");
}
