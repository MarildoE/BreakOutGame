#include "Brick_Manager.h"

Brick_Manager::Brick_Manager(int linhas_mapa, int colunas_mapa) : linhas_mapa(linhas_mapa), colunas_mapa(colunas_mapa)
{
	//
}
int Brick_Manager::colunas_mapa_atuais() const
{
	return colunas_mapa;
}
int Brick_Manager::linhas_mapa_atuais() const
{
	return linhas_mapa;
}
const list <Brick>& Brick_Manager::todos_bricks() const
{
	return bricks;
}
void Brick_Manager::limpar_bricks()
{
	bricks.clear();
}
int Brick_Manager::numero_bricks() const
{
	return bricks.size();
}

void Brick_Manager::criar_bricks(int largura_total, int y_inical)
{
	limpar_bricks(); //vamos assegurar que nao tem lada nada, só por segurança
	int largura_brick = 6;
	int espacamento = 1;//espaçamento horizontal entre bricks
	int espacamento_vertical = 3; // espaçamento vertical entre linhas

	int largura_total_bricks;
	largura_total_bricks = colunas_mapa* (largura_brick + espacamento) - espacamento;
	int inicio_x;
	inicio_x = (largura_total - largura_total_bricks) / 2;
	int linha;
	int coluna;
	for (linha = 0; linha < linhas_mapa; linha++)
	{
		// Definir cor por linha (ciclo de cores 1-7)
		int cor_linha = (linha % 7) + 1; // Cores de 1 a 7
		
		for (coluna = 0; coluna < colunas_mapa; coluna++)
		{
			int x;
			int y;
			x = inicio_x + coluna * (largura_brick + espacamento);
			y = y_inical + linha * espacamento_vertical;

			Brick novo_brick(x, y, largura_brick, 2, cor_linha);//chamamos o construtor com cor
			bricks.push_back(novo_brick);//insere na lista
		}
	}
}

bool Brick_Manager::remover_brick(int x, int y)
{
	for (auto it = bricks.begin(); it != bricks.end(); ++it)
	{
		int brick_x = it->pos_x_atual_b();
		int brick_y = it->pos_y_atual_b();
		int brick_largura = it->largura_atual_b();
		
		// Verifica se as coordenadas (x, y) estão dentro do brick
		if (y == brick_y || y == brick_y + 1)
		{
			if (x >= brick_x && x < brick_x + brick_largura)
			{
				bricks.erase(it);
				return true;
			}
		}
	}
	return false;
}
