#pragma once
#include "Ball.h"

class Ball_UI: public Ball
{
	//
	public:
		Ball_UI(int p_x = 0, int p_y = 0, int direcao_x = 1, int direcao_y = -1, int velocidade = 1);
		void desenhar() const;
		void apagar() const;
		
};