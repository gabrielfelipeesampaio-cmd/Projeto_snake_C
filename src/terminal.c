#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <conio.h>
#include "terminal.h"

void terminal_iniciar() {
    system("cls");
    printf("\033[?25l");            
}

void terminal_finalizar() {
    printf("\033[?25h");           
}

void terminal_cursor_inicio() {
    printf("\033[H");               
}

char terminal_tecla() {
    char tecla = 0;
    while (_kbhit()) {              
        tecla = (char)tolower(_getch());
    }
    return tecla;
}

void terminal_limpar(void){
    system("cls");
}

char terminal_esperar_tecla(void){
    return (char) tolower(_getch());
}

void terminal_esperar(int ms) {
    clock_t fim = clock() + (clock_t)ms * CLOCKS_PER_SEC / 1000;
    while (clock() < fim) {
        // se rodar isso aqui é espera ocupada
    }
}

void terminal_digitar(const char *texto, int ms){
    for(int i = 0; texto[i] != '\0'; i++){
        putchar(texto[i]);
        fflush(stdout); // se nao dá tudo errado
        terminal_esperar(ms);
    }
}