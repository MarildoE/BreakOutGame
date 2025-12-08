#include "Paddle_PDC.h"
Paddle_PDC::Paddle_PDC(int comprimento):Paddle(comprimento), pos_y(0) //recebe comprimento, inicializa o construtor paddle com comprimento e damos pos_y
{
	//
}

int Paddle_PDC::pos_y_atual()const
{
	return pos_y;
}
void Paddle_PDC::inicializar(int max_colunas, int linhas_totais)
{
	pos_y = linhas_totais - 3; //AJUSTAR ALTURA AQUI MENOR NUMERO, MAIS JUNTO AO "FLOOR"
	
	int centro_x;
	centro_x = (max_colunas -comprimento_atual())/2;
	nova_pos_x(centro_x); //começar centrado;
}
void Paddle_PDC::desenhar_paddle() const
{
	int x;
	x = pos_x_atual();
	int comp;
	comp = comprimento_atual();

	attron(A_REVERSE);//destacar paddle

	int i;
	for (i = 0; i < comp; i++)
	{
		mvprintw(pos_y, x + i, "=");//alterar aqui como fica o desenho do paddle
	}
	attroff(A_REVERSE);
}
void Paddle_PDC::apagar_paddle() const
{
	int x;
	x = pos_x_atual();
	int comp;
	comp = comprimento_atual();

	int i;
	for (i = 0; i < comp; i++)
	{
		mvprintw(pos_y, x + i, " "); //espaço vazio
	}
}
void Paddle_PDC::processar_input(int tecla, int max_colunas)
{
	if (tecla == KEY_MOUSE)
	{
		MEVENT evento;
		if (nc_getmouse(&evento) == OK)
		{
			int nova_x;
			nova_x = evento.x - (comprimento_atual() / 2);
			if (nova_x < 0)
			{
				nova_x = 0;
			}
			if (nova_x + comprimento_atual() > max_colunas)
			{
				nova_x = max_colunas - comprimento_atual();
			}
			if (nova_x !=pos_x_atual())
			{
				apagar_paddle();
				nova_pos_x(nova_x);
				desenhar_paddle();
			}
		}
	}
	else if (tecla == KEY_LEFT)
	{
		if (limite_esquerdo(0))
		{
			apagar_paddle();
			mover_esquerda();
			desenhar_paddle();
		}
	}
	else if (tecla == KEY_RIGHT)
	{
		if (limite_direito(max_colunas))
		{
			apagar_paddle();
			mover_direita();
			desenhar_paddle();
		}
	}
}
