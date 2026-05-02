#ifndef VISUAL_H
#define VISUAL_H
#include <conio2.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>
void padrao(void){
	textcolor(7);//cor padrão
	textbackground(0);//fundo padrão
}
void Moldura(int CI, int LI, int CF, int LF)
{
    int i;
    textcolor(9);
    gotoxy(CI, LI);
    printf("%c", 201);
    gotoxy(CI, LF);
    printf("%c", 200);
    gotoxy(CF, LI);
    printf("%c", 187);
    gotoxy(CF, LF);
    printf("%c", 188);
    for (i = CI + 1; i < CF; i++)
    {
        gotoxy(i, LI);
        printf("%c", 205);
        gotoxy(i, LF);
        printf("%c", 205);
    }
    for (i = LI + 1; i < LF; i++)
    {
        gotoxy(CI, i);
        printf("%c", 186);
        gotoxy(CF, i);
        printf("%c", 186);
    }
    textcolor(7);
}
void ClearTela(void) //criar em breve
{ // limpa tela pricipal e mensagem
    int x, y;
    for (x = 1; x <= 79; x++)
    {
        for (y = 1; y <= 20; y++)
        {
            gotoxy(x, y);
            printf(" ");
        }
    }

}

void MolduraColorida(int CI, int LI, int CF, int LF, int corTopo, int corBase, int corEsquerda, int corDireita) {
    int i;
    // Canto superior esquerdo
    textcolor(corEsquerda);
    gotoxy(CI, LI);
    printf("%c", 201);
    gotoxy(CI, LF);
    printf("%c", 200);
    textcolor(corDireita);
    gotoxy(CF, LI);
    printf("%c", 187);
    gotoxy(CF, LF);
    printf("%c", 188);
    textcolor(corTopo);
    for (i = CI + 1; i < CF; i++) {
        gotoxy(i, LI);
        printf("%c", 205);
    }
    textcolor(corBase);
    for (i = CI + 1; i < CF; i++) {
        gotoxy(i, LF);
        printf("%c", 205);
    }
    textcolor(corEsquerda);
    for (i = LI + 1; i < LF; i++) {
        gotoxy(CI, i);
        printf("%c", 186);
    }
    textcolor(corDireita);
    for (i = LI + 1; i < LF; i++) {
        gotoxy(CF, i);
        printf("%c", 186);
    }
    textcolor(15);
}






/* Tabela de cores (textcolor()):

BLACK = 0
BLUE = 1
GREEN = 2
CYAN = 3
RED = 4
MAGENTA = 5
BROWN = 6
LIGHTGRAY = 7
DARKGRAY = 8
LIGHTBLUE = 9
LIGHTGREEN = 10
LIGHTCYAN = 11
LIGHTRED = 12
LIGHTMAGENTA = 13
YELLOW = 14
WHITE = 15*/
void teclaInvalida(void){
	gotoxy(41, 29);
    printf("TECLA INVALIDA, APERTA UMA TECLA VALIDA!");
    Sleep(1000);
    gotoxy(41,29);
    printf("                                        ");
}


#endif
