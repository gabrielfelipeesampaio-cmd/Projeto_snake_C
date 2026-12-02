#include <stdlib.h>
#include "snake.h"

struct NO_corpo *create_NO(int x, int y){
    struct NO_corpo *novo = (struct NO_corpo*) malloc(sizeof(struct NO_corpo));
    novo->X = x;
    novo->Y = y;

    novo->ant = novo->prox =  NULL;
    return novo;
};

void cobra_iniciar(struct COBRA *c, int x, int y){
    int tam = 1;
    struct NO_corpo *novo = create_NO(x, y);
    c->ini = c->fim = novo;
    c->flag_head = ponta_ini;
    c->tamanho = tam;

}

void inserir_ini(struct COBRA *c, int x, int y){
    struct NO_corpo *novo = create_NO(x, y);
    
    if(!c->ini){
        c->ini = c->fim = novo;
    } else{
        novo->prox = c->ini;
        c->ini->ant = novo;
        c->ini = novo;
    }

    c->tamanho++;

}

void inserir_fim(struct COBRA *c, int x, int y){
    struct NO_corpo *novo = create_NO(x, y);
    
    if(!c->fim){
        c->fim = c->ini = novo;
    } else {
        c->fim->prox = novo;
        novo->ant = c->fim;
        c->fim = novo;
    }
    c->tamanho++;
}

void remover_fim(struct COBRA *c){
    if(!c) exit(1);
    
    struct NO_corpo *aux = c->fim;
    
    if(c->ini == c->fim){ c->ini = c->fim = NULL;}
    else{
        c->fim = aux->ant;
        c->fim->prox = NULL;

    free(aux);
    c->tamanho--;
    }

}

void remover_ini(struct COBRA *c){
    if(!c) exit (1);
    struct NO_corpo *aux = c->ini;

    if(c->ini == c->fim){
        c->ini = c->fim = NULL;
    } else{
        c->ini = aux-> prox;
        c->ini->ant = NULL;
    }
    free(aux);
    c->tamanho--;

}

void mata_cobra(struct COBRA *c){
    if(!c) exit(1);
    struct NO_corpo *aux = c->ini;

    while(aux){
        struct NO_corpo *aux2 = aux->prox;
        free(aux);
        aux = aux2;
    }
    c->ini = c->fim = NULL;
    c->tamanho = 0;
}

struct NO_corpo *cabeca(struct COBRA *c){
    if(c->flag_head == ponta_ini) return c->ini;
    else{
        return c->fim;
    }
}

void movimento(struct COBRA *c, int velx, int vely){
    struct NO_corpo *head = cabeca(c);
    int nova_x = head->X + velx;
    int nova_y = head->Y + vely;

    if(c->flag_head == ponta_ini){
        inserir_ini(c, nova_x, nova_y);
        remover_fim(c);
    } else{
        inserir_fim(c, nova_x, nova_y);
        remover_ini(c);
    }

}