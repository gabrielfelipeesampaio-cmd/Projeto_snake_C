#include <stdio.h>
#include "game.h"
#include "terminal.h"
#include "snake.h"

int main(){
    struct COBRA cobra_ofc;
    int velX = 1;
    int velY = 0;
    int vai_rodar = 1;

    terminal_iniciar();
    telinha_ini();
    terminal_esperar_tecla();
    terminal_limpar();

    cobra_iniciar(&cobra_ofc, LARGURA / 2, ALTURA / 2);
    inserir_fim(&cobra_ofc, LARGURA / 2 - 1, ALTURA / 2);
    inserir_fim(&cobra_ofc, LARGURA / 2 - 2 , ALTURA / 2);
    inserir_fim(&cobra_ofc, LARGURA / 2 - 3, ALTURA / 2);

    while(vai_rodar){
        char tecla = terminal_tecla();

        if(tecla == 'w' && velY != 1){
            velX = 0;
            velY = -1;
        } else if(tecla == 's' && velY != -1){
            velX = 0;
            velY = 1;
        } else if(tecla == 'a' && velX != 1){
            velX = -1;
            velY = 0;
        } else if(tecla == 'd' && velX != -1){
            velX = 1;
            velY = 0;
        } else if(tecla == 'q'){
            vai_rodar = 0;
        }

        movimento(&cobra_ofc, velX, velY);

        struct NO_corpo *head = cabeca(&cobra_ofc);

        if(head->X <= 0 || head->Y >= LARGURA - 1 || head->Y <= 0 || head->Y >= ALTURA - 1){
            vai_rodar = 0;
        }

        else {
            print_matrix(&cobra_ofc);
            terminal_esperar(250);
        }
    }
    terminal_finalizar();
    printf("\nFim de jogo.\n");
    return 0;
}

