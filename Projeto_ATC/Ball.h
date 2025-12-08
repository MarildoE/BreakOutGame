#pragma once

class Ball 
{
	int px;
	int py;
	int direcao_x; //-1 esquerda, 1 direita
	int direcao_y; //-1 cima, 1 baixo
	//int angulo; //em graus, 0 a 360, para futuras implementações
	int velocidade; //em unidades de celulas por movimento

	public:
		Ball(int p_x = 0, int p_y = 0, int direcao_x = 1, int direcao_y = -1, int velocidade = 1);
		int pos_atualX() const;
		int pos_atualY() const;
		int direcao_atualX() const;
		int direcao_atualY() const;
		int velocidade_atual() const;
		void mover();
		void lancar();
		void inverter_direcao_x();
		void inverter_direcao_y();
};