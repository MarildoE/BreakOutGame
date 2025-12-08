#pragma once
#include<curses.h>
class Paddle //implementar com rato
{
	int pos_x;
	int comprimento;

public:
	Paddle(int comprimento = 7); //alterar no construtor no player pdc
	int pos_x_atual() const;
	void nova_pos_x(int n_p);
	int comprimento_atual() const;
	void mover_esquerda();
	void mover_direita();
	bool limite_esquerdo(int limite=0) const;//ecra começa em 0
	bool limite_direito(int limite) const;
};