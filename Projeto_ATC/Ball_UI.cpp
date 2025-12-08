 #include "Ball_UI.h"
#include <curses.h>

Ball_UI::Ball_UI(int p_x, int p_y, int direcao_x, int direcao_y, int velocidade) : Ball(p_x, p_y, direcao_x, direcao_y, velocidade)
{}

void Ball_UI::desenhar() const
{
	mvprintw(pos_atualY(), pos_atualX(), "O");
}

void Ball_UI::apagar() const
{
	mvprintw(pos_atualY(), pos_atualX(), " ");//apaga a bola
}

