#include <stdio.h>
#include <stdlib.h>
#include "domino.h"

int main() {
    Domino *dom;
    int n, x, y, test = 1;

    while (1) {
        scanf("%d", &n);
        if (n == 0) 
        	break;
        dom = DominoCria();
        dom->npecas = n; 

        for (int i = 0; i < n; i++) {
            scanf("%d %d", &x, &y);
            DominoAdicionaPeca(dom, x, y);
        }

        printf("Test %d:\n", test++);
        if (DominoEhPossivelOrganizar(dom)) {
            printf("YES\n");
            DominoImprime(dom);
        } else {
            printf("NO\n");
        }
        printf("\n");

        DominoDestroi(dom);
    }

    return 0;
}