#include <stdio.h>
#include <stdlib.h>
#include "domino.h"


// Cria uma lista vazia que armazena as peças
Domino *DominoCria() {
    Domino *dom = (Domino *)malloc(sizeof(Domino));
    if (!dom) {
        printf("ERRO: memória não alocada!\n");
        exit(1);
    }
    dom->inicio = NULL;
    dom->npecas = 0;
    return dom;
}

// Libera toda a memória
void DominoDestroi(Domino *dom) {
    Peca *atual = dom->inicio;
    while (atual) {
        Peca *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    free(dom);
}

// Adiciona uma peça ao final da lista
void DominoAdicionaPeca(Domino *dom, int x, int y) {
    Peca *nova = (Peca *)malloc(sizeof(Peca));
    if (!nova) {
        printf("ERRO: memória não alocada!\n");
        exit(1);
    }
    nova->x = x;
    nova->y = y;
    nova->prox = NULL;
    nova->usada = 0;

    if (!dom->inicio) {
        dom->inicio = nova;
    } else {
        Peca *atual = dom->inicio;
        while (atual->prox)
            atual = atual->prox;
        atual->prox = nova;
    }
}

// Função recursiva para encontrar uma sequência válida 
int DominoResolve(Peca *atual, Peca *inicio, int usadas, int total, Domino *dom) {
    dom->solucao[usadas - 1] = atual; // Armazena a peça na posição correta

    if (usadas == total) 
        return 1; // Encontramos uma solução válida

    Peca *p = inicio;
    while (p) {
        if (!p->usada) { 
            if (atual->y == p->x) { // Testa sem girar a peça
                p->usada = 1;
                if (DominoResolve(p, inicio, usadas + 1, total, dom)) 
                    return 1;
                p->usada = 0;
            }
            if (atual->y == p->y) { // Testa girando a peça
                int temp = p->x;
                p->x = p->y;
                p->y = temp;

                p->usada = 1;
                if (DominoResolve(p, inicio, usadas + 1, total, dom)) 
                    return 1;
                p->usada = 0;

                // Desfaz a rotação
                temp = p->x;
                p->x = p->y;
                p->y = temp;
            }
        }
        p = p->prox;
    }
    return 0;
}

// Conta a frequência de cada número nas peças de dominó
void ContaFrequencia(Domino *dom, int freq[7]) {
    for (int i = 0; i < 7; i++)
        freq[i] = 0;

    Peca *p = dom->inicio;
    while (p) {
        freq[p->x]++;
        freq[p->y]++;
        p = p->prox;
    }
}

// Coloca números de frequência ímpar fiquem no início ou no fim
void OrganizaPecas(Domino *dom, int freq[7]) {
    Peca *imp = NULL, *par = NULL;
    Peca **fimImp = &imp, **fimPar = &par;
    
    Peca *p = dom->inicio;
    while (p) {
        Peca *prox = p->prox;
        p->prox = NULL;
        
        if ((freq[p->x] % 2 == 1) || (freq[p->y] % 2 == 1)) {
            *fimImp = p;
            fimImp = &p->prox;
        } else {
            *fimPar = p;
            fimPar = &p->prox;
        }
        
        p = prox;
    }
    if (imp) {
        dom->inicio = imp;
        *fimImp = par;
    } else {
        dom->inicio = par;
    }
}

// Atualiza a função principal para considerar a nova organização
int DominoEhPossivelOrganizar(Domino *dom) {
    if (!dom->inicio) 
        return 0;
    
    int freq[7], countImpares = 0;
    ContaFrequencia(dom, freq);
    
    // Conta quantos números aparecem um número ímpar de vezes
    for (int i = 0; i < 7; i++) {
        if (freq[i] % 2 == 1) {
            countImpares++;
        }
    }
    
    if (countImpares > 2) 
        return 0;
    
    OrganizaPecas(dom, freq);
    
    Peca *p = dom->inicio;
    while (p) {
        p->usada = 1;
        if (DominoResolve(p, dom->inicio, 1, dom->npecas, dom)) 
            return 1;
        p->usada = 0;
        p = p->prox;
    }
    return 0;
}



// Função para imprimir 
void DominoImprime(Domino *dom) {
    for (int i = 0; i < dom->npecas; i++) {
        printf("%d%d", dom->solucao[i]->x, dom->solucao[i]->y);
        if (i < dom->npecas - 1) 
            printf("|");
    }
    printf("\n");
}