#pragma once
#include "Paddle.h"

class Paddle_PDC: public Paddle
{
	int pos_y; //fixo mas podemos mudar se fizer falta ajustes na UI

	public:
		Paddle_PDC(int comprimento=7); //por defeito
		void inicializar(int max_colunas, int linhas_totais);
		void desenhar_paddle() const;
		void apagar_paddle() const;
		void processar_input(int tecla, int max_colunas);
		int pos_y_atual() const;//NAO SEI SE VOU IMPLEMENTAR. ALTURA PARECE-ME BEM

};