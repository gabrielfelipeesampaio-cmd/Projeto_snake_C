#include <stdio.h>
#include <stdlib.h>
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
    int esp_x = 0, esp_y = 0;
    int esp_ativa = 0;
    int esp_tempo = 0;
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
        } else if(tecla == 'i'){
            inverter_cobra(&cobra_ofc, &velX, &velY);
        }

        

        struct NO_corpo *head = cabeca(&cobra_ofc);
        int proximo_x = head->X + velX;         
        int proximo_y = head->Y + velY;

        if(proximo_x <= 0 || proximo_x >= LARGURA - 1 || proximo_y <= 0 || proximo_y >= ALTURA - 1|| !testa_pos(&cobra_ofc, proximo_x, proximo_y)){
            printf("A cobra morreu, melhore :(\n");
            printf("\n[1] para jogar novamente [0] Para se despedir");
            int nova_chance;
            scanf("%d", &nova_chance);
            if(nova_chance){
                continue;
            } else{
                vai_rodar = 0;
            }
    }
        
        else {
            int cresceu = (proximo_x == maca_x && proximo_y == maca_y);
            int inverteu = (esp_ativa && proximo_x == esp_x && proximo_y == esp_y );
            movimento(&cobra_ofc, velX, velY, cresceu);

            if(cresceu){
                pontos = pontos + 20;
                sortear_maca(&cobra_ofc, &maca_x, &maca_y);
            } 

            if(inverteu){
                esp_ativa = 0;
                pontos = pontos + 50;
                inverter_cobra(&cobra_ofc, &velX, &velY);
            }else if (esp_ativa){
                esp_tempo--;
                if(esp_tempo <= 0){
                    esp_ativa = 0;
                }
            }else if(rand() % 30 == 0){
                sortear_especial(&cobra_ofc, maca_x, maca_y, &esp_x, &esp_y);
                esp_ativa = 1;
                esp_tempo = 40;
            }
            //inverter_cobra(&cobra_ofc, &velX, &velY);

            print_matrix(&cobra_ofc, maca_x, maca_y, pontos,  esp_ativa, esp_x, esp_y );
            terminal_esperar(250);
        }

    }
    terminal_finalizar();
    mata_cobra(&cobra_ofc);
    if(!cobra_ofc.ini && !cobra_ofc.fim){
        printf("A cobra morreu\n\n");
    }

    printf("\nFim de jogo.\n");
    return 0;

}
