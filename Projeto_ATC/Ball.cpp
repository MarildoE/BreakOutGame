#include "Ball.h"

Ball::Ball(int p_x, int p_y, int direcao_x, int direcao_y, int velocidade) : px(p_x), py(p_y), direcao_x(direcao_x), direcao_y(direcao_y), velocidade(velocidade)
{}

int Ball::pos_atualX() const
{
	return px;
}

int Ball::pos_atualY() const
{
	return py;
}

int Ball::direcao_atualX() const
{
	return direcao_x;
}

int Ball::direcao_atualY() const
{
	return direcao_y;
}
int Ball::velocidade_atual() const
{
	return velocidade;
}

void Ball::mover()
{
	px += direcao_x * velocidade;
	py += direcao_y * velocidade;
}

void Ball::lancar()
{
	px = 1;
	py = 1;
	direcao_x = 1;
	direcao_y = -1;
	velocidade = 2;
}

void Ball::inverter_direcao_x()
{
	direcao_x = -direcao_x;
}	


void Ball::inverter_direcao_y()
{
	direcao_y = -direcao_y;
}