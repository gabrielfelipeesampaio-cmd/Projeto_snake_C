#include <stdio.h>
#include "game.h"
#include "terminal.h"
#include "snake.h"

int main(){
    struct COBRA cobra_ofc;
    int velX = 1;
    int velY = 0;
    int vai_rodar = 1;

    //segunda parte

    int maca_x, maca_y;
    int pontos = 0;
    

    terminal_iniciar();
    telinha_ini();
    terminal_esperar_tecla();
    terminal_limpar();

    cobra_iniciar(&cobra_ofc, LARGURA / 2, ALTURA / 2);
    inserir_fim(&cobra_ofc, LARGURA / 2 - 1, ALTURA / 2);
    inserir_fim(&cobra_ofc, LARGURA / 2 - 2 , ALTURA / 2);
    inserir_fim(&cobra_ofc, LARGURA / 2 - 3, ALTURA / 2);

    sortear_maca(&cobra_ofc, &maca_x, &maca_y);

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

        

        struct NO_corpo *head = cabeca(&cobra_ofc);
        int proximo_x = head->X + velX;         
        int proximo_y = head->Y + velY;

        if(proximo_x <= 0 || proximo_y >= LARGURA - 1 || proximo_y <= 0 || proximo_y <= 0 || proximo_y >= ALTURA - 1 || !(testa_pos(&cobra_ofc, proximo_x, proximo_y))){
            vai_rodar = 0;                  
        } else {
            int cresceu = (proximo_x == maca_x && proximo_y == maca_y);

            movimento(&cobra_ofc, velX, velY, cresceu);

            if(cresceu){
                pontos = pontos + 20;
                sortear_maca(&cobra_ofc, &maca_x, &maca_y);
            }

            print_matrix(&cobra_ofc, maca_x, maca_y, pontos);
            terminal_esperar(250);
        }

    }
    terminal_finalizar();
    printf("\nFim de jogo.\n");
    return 0;

}
