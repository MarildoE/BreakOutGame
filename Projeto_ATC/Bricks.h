#pragma once

class Brick
{//aight, vou por com _b para nao confundir apesar de achar que nao deve dar me...asneira
	int pb_x;
	int pb_y;
	int largura_b;
	int cor; // Cor do brick (1-7)
	//int pontos; quantos pontos vai valer, a implementar

	public:
		Brick(int pb_x = 0, int pb_y = 0, int largura_b = 5, int altura_b = 2, int cor = 1);
		int pos_x_atual_b() const;
		int pos_y_atual_b() const;
		int largura_atual_b() const;
		int cor_atual_b() const;
};