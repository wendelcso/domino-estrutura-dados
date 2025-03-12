#ifndef DOMINO_H
#define DOMINO_H
#define TOTPECAS 28

typedef struct Peca {
    int x, y;
    struct Peca *prox;
    int usada;
} Peca;

typedef struct {
    Peca *inicio;
    Peca *solucao[TOTPECAS];
    int npecas; 
} Domino;


Domino *DominoCria();
void DominoDestroi(Domino *dom);
void DominoAdicionaPeca(Domino *dom, int x, int y);
void DominoImprime(Domino *dom);
int DominoEhPossivelOrganizar(Domino *dom);
int DominoResolve(Peca *atual, Peca *inicio, int usadas, int total, Domino *dom);
void ContaFrequencia(Domino *dom, int freq[7]);
void OrganizaPecas(Domino *dom, int freq[7]);

#endif