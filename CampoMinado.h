#ifndef CAMPO_MINADO_H
#define CAMPO_MINADO_H

#include <stdio.h>

#define BOMB_VALUE -1

enum CODES {
    VALID,
    INVALID_INPUT,
    LOSE_GAME,
    WIN_GAME
};

void startField(const int height, const int width, const int numberOfBombs);
void closeField(void);

void printFieldComplete();
void printFieldIncomplete();

enum CODES checkPositionOfUser(int y, int x);

#endif