#include "Paddle.h"

Paddle::Paddle(int comprimento) : pos_x(0), comprimento(comprimento)
{
	//
}
int Paddle::pos_x_atual() const
{
	return pos_x;
}
int Paddle::comprimento_atual()const
{
	return comprimento;
}
void Paddle::nova_pos_x(int n_p)
{
	pos_x = n_p;
}
void Paddle::mover_esquerda()
{
	pos_x--;
}
void Paddle::mover_direita()
{
	pos_x++;
}
bool Paddle::limite_esquerdo(int limite) const
{
	return(pos_x > limite);
}
bool Paddle::limite_direito(int limite) const
{
	return(pos_x + comprimento < limite); //atencao ao comprimento
}