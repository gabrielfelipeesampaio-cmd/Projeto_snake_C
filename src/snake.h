#ifndef SNAKE_H
#define SNAKE_H

#define ponta_ini 0
#define ponta_fim 1

struct NO_corpo{
    int X;
    int Y;
    struct NO_corpo *ant;
    struct NO_corpo *prox;
};

struct COBRA{
    struct NO_corpo *ini;
    struct NO_corpo *fim;

    int flag_head;
    int tamanho;
};

struct NO_corpo *create_NO(int x, int y);
void cobra_iniciar(struct COBRA *c, int x, int y);

void inserir_ini(struct COBRA *c, int x, int y);
void inserir_fim(struct COBRA *c, int x, int y);

void remover_ini(struct COBRA *c);
void remover_fim(struct COBRA *c);

void mata_cobra(struct COBRA *c);

#endif