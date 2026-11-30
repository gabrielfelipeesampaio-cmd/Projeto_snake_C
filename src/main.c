#include <stdio.h>
#include "game.h"
#include "terminal.h"

int main(){
    int posX = LARGURA /2;
    int posY = ALTURA /2;
    int velX = 1;
    int velY = 0;
    int vai_rodar = 1;

    terminal_iniciar();
    telinha_ini();
    terminal_esperar_tecla();
    terminal_limpar();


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

        posX = posX + velX;
        posY = posY + velY;

        if(posX <= 0 || posX >= LARGURA -1 || posY <= 0 || posY >= ALTURA - 1) { vai_rodar = 0;}

        else {
            print_matrix(posX, posY);
            terminal_esperar(250);
        }
    }
    terminal_finalizar();
    printf("\nFim de jogo.\n");
    return 0;
}

