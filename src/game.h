#ifndef GAME_H
#define GAME_H
#include "snake.h"

#define LARGURA 40
#define ALTURA 15

void print_matrix(struct COBRA *c, int maca_linha, int maca_coluna, int ponto, int especial, int xesp, int yesp); //vai começar 
void telinha_ini();
void sortear_maca(struct COBRA * c, int *plinha, int *pcoluna);
void sortear_especial(struct COBRA *c, int maca_x, int maca_y, int *eixo_x, int *eixo_y);


#endif