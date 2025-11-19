#include "CampoMinado.h"
#include <stdlib.h>
#include <time.h>

char ** incompleteField;
int ** completeField;

int row = 0;
int col = 0;
int maxBombs = 0;

int checkIfUsersWinGame(int played);

void fillField();
void fillEmptyTilesOnField();

void generateRandomPositionForBomb();

int isThereAnBomb(int row, int col);
int isTileInsideRange(int y, int x);

int getRandomNumber(const int max);

int checkIfUsersWinGame(int played) {
    return played >= (row * col) - maxBombs;
}

void startField(const int height, const int width, const int numberOfBombs) {

    row = height;
    col = width;
    maxBombs = numberOfBombs;

    incompleteField = (char **)malloc(row * sizeof(char *));
    completeField = (int **)malloc(row * sizeof(int *));

    for(int i=0; i<row; i++) {
        incompleteField[i] = (char *)malloc(col * sizeof(char));
        completeField[i] = (int *)malloc(col * sizeof(int));
    }

    for(int i=0; i<row; i++)
        for(int j=0; j<col; j++) {
            incompleteField[i][j] = 'X';
            completeField[i][j] = 0;
        }


    generateRandomPositionForBomb(completeField);

    fillField(completeField);
}

void closeField() {
    for (int i = 0; i < row; i++) {
        free(incompleteField[i]);
        free(completeField[i]);
    }

    free(incompleteField);
    free(completeField);
}

void printFieldComplete() {
    for(int i=0; i<row; i++) {
        for(int j=0; j<col; j++) {
            int tile = completeField[i][j];
            if(tile != -1)
                printf(" %d  ", tile);
            else
                printf("%d  ", tile);
        }
        printf("\n\n");
    }
}

void printFieldIncomplete() {
    for(int i=0; i<row; i++) {
        for(int j=0; j<col; j++) {
            char tile = incompleteField[i][j];
            if(tile != 'X')
                printf("%d  ", tile);
            else
                printf("%c  ", tile);
        }
        printf("\n\n");
    }
}

enum CODES checkPositionOfUser(int y, int x) {

    static int played = 0;

    if(!isTileInsideRange(y, x))
        return INVALID_INPUT;

    if(isThereAnBomb(y, x))
        return LOSE_GAME;

    int incompleteFieldValue = (int)incompleteField[y][x];
    int completeFieldValue = completeField[y][x];

    if(incompleteFieldValue != completeFieldValue) {
        incompleteField[y][x] = completeFieldValue;
        ++played;
    }

    fillEmptyTilesOnField(y, x);

    if(checkIfUsersWinGame(played))
        return WIN_GAME;

    return VALID;
}

void fillField() {
    for(int i=0; i<row; i++)
        for(int j=0; j<col; j++)
            if(isThereAnBomb(i, j)) {
                for(int g=-1; g<=1; g++)
                    for(int k=-1; k<=1; k++) {
                        int y = i + g;
                        int x = j + k;

                        if(g == 0 && k == 0) continue;
                        if(!isTileInsideRange(y, x)) continue;
                        
                        if(!isThereAnBomb(y, x))
                            completeField[y][x]++;
                    }
            }
}

void fillEmptyTilesOnField(int y, int x) {

}

int isTileInsideRange(int y, int x) {
    if(((y < 0) || (y >= row)) || ((x < 0) || (x >= col)))
        return 0;
    return 1;
}

int isThereAnBomb(int row, int col) {
    return completeField[row][col] == BOMB_VALUE;
}

void generateRandomPositionForBomb() {
    srand(time(NULL));
    
    for(int i=0; i<maxBombs; i++) {
        int rowToPutAnNewBomb = getRandomNumber(row - 1);
        int colToPutAnNewBomb = getRandomNumber(col - 1);

        while(isThereAnBomb(rowToPutAnNewBomb, colToPutAnNewBomb)) {
            rowToPutAnNewBomb = getRandomNumber(row - 1);
            colToPutAnNewBomb = getRandomNumber(col - 1);
        }

        completeField[rowToPutAnNewBomb][colToPutAnNewBomb] = BOMB_VALUE;
    }
}

int getRandomNumber(const int max) {
    return rand() % (max + 1);
}