#include "Brick_PDC.h"
#include "Bricks.h"
#include "Brick_Manager.h"

Brick_PDC::Brick_PDC(int linhas_mapa, int colunas_mapa) : Brick_Manager(linhas_mapa, colunas_mapa)
{
	//
}
void Brick_PDC::desenhar_todos() const
{
	const list <Brick>& lista_bricks = todos_bricks();//tem de ser const
	list <Brick>::const_iterator it;//iterator tem de ser const tbm
	for (it = lista_bricks.begin(); it != lista_bricks.end(); it++)
	{
		desenhar_brick(*it);
	}
}
void Brick_PDC::desenhar_brick(const Brick& brick) const
{
	int x;
	x = brick.pos_x_atual_b();
	int y;
	y = brick.pos_y_atual_b();
	int largura;
	largura = brick.largura_atual_b();
	int cor;
	cor = brick.cor_atual_b();

	// Ativar cor (pair = cor de fundo + cor de texto)
	attron(COLOR_PAIR(cor));
	attron(A_REVERSE);//INVERTE CARACTER
	
	int i;
	for (int i = 0; i < largura; i++)
	{
		mvprintw(y, x + i, " ");//CONTRARIO DE ESPAÇO É UM BLOCO SOLIDO
	}
	
	attroff(A_REVERSE);
	attroff(COLOR_PAIR(cor));
}
void Brick_PDC::apagar_brick(const Brick& brick) const
{
	int x;
	x = brick.pos_x_atual_b();
	int y;
	y = brick.pos_y_atual_b();
	int largura;
	largura = brick.largura_atual_b();
	int linha;
	for (linha = 0; linha < 2; linha++)
	{
		for (int i = 0; i < largura; i++)
		{
			mvprintw(y + linha, x + 1, " ");
		}
	}
}
