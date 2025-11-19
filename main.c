#include "CampoMinado.h"

#define DEVELOPMENT 1

#define WIDHT 9
#define HEIGHT 9

#define MAX_BOMBS 10

#if (WIDHT * HEIGHT) < MAX_BOMBS
    #error Você não pode fazer um campo somente de bombas!
#endif

int main() {

    startField(HEIGHT, WIDHT, MAX_BOMBS);

    printf("============= CAMPO MINADO =============\n");
    printf("Digite -1 quando quiser parar o programa.\n");

    #if DEVELOPMENT
        printFieldComplete();
    #else
        printFieldIncomplete();
    #endif

    while(1) {
        printf("Digite os valores de Y (^) e X (>) respectivamente: ");
        int x, y;
        scanf("%d %d", &y, &x);

        if(x == -1 || y == -1) {
            printf("Encerrando o programa.");
            break;
        }

        enum CODES result = checkPositionOfUser(y, x);

        int isGameFinished = 0;

        switch(result) {
            case VALID:
                printf("-------------------\n");
                printFieldIncomplete();
                break;
            case INVALID_INPUT:
                printf("Os limites devem estar dentro de um quadrado [%d, %d].\n", HEIGHT, WIDHT);
                break;
            case LOSE_GAME:
                printf("Você perdeu o jogo. Tente novamente!\n");
                printFieldComplete();
                isGameFinished = 1;
                break;
            case WIN_GAME:
                printf("Você ganhou o jogo. Parabéns!\n");
                printFieldComplete();
                isGameFinished = 1;
                break;
        }

        if(isGameFinished) {
            closeField();
            break;
        }
    }

    return 0;
}