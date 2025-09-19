#ifndef GRAFO_PONDERADO_H
#define GRAFO_PONDERADO_H

typedef struct NoLista {
    int destino;
    int peso;
    struct NoLista* proximo;
} NoLista;

typedef struct ListaAdjacencia {
    NoLista* cabeca;
} ListaAdjacencia;

typedef struct GrafoPonderado {
    int numCidades;
    ListaAdjacencia* listasAdj;
} GrafoPonderado;

GrafoPonderado *alocarGrafo(int numCidades);
void desalocarGrafo(GrafoPonderado *grafo);
void leGrafo(GrafoPonderado *grafo);
void encontraCaminho(GrafoPonderado *grafo, int *caminho, int *distancia);
void imprimeCaminho(int *caminho, int distancia, int numCidades);
void imprimeTempo(double tempo);
void ordenaLista(ListaAdjacencia* lista);
void imprimeOrdenado(GrafoPonderado *grafo);

#endif