#include "Bricks.h"
Brick::Brick(int pb_x, int pb_y, int largura_b, int altura_b, int cor) : pb_x(pb_x), pb_y(pb_y), largura_b(largura_b), cor(cor)
{
	//
}

int Brick::largura_atual_b() const
{
	return largura_b;
}
int Brick::pos_x_atual_b() const
{
	return pb_x;
}
int Brick::pos_y_atual_b() const
{
	return pb_y;
}
int Brick::cor_atual_b() const
{
	return cor;
}
