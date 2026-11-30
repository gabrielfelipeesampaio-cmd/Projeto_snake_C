#ifndef TERMINAL_H
#define TERMINAL_H

void terminal_iniciar();
void terminal_finalizar();
void terminal_cursor_inicio();
char terminal_tecla();      /* devolve a tecla em minuscula, ou 0 se nao houve */
void terminal_esperar(int ms);
void terminal_digitar(const char *texto, int ms);
void terminal_limpar();
char terminal_esperar_tecla();

#endif