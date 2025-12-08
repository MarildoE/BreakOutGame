#pragma once
#include "Bricks.h"
#include <list>
#include <curses.h>
using namespace std;

class Brick_Manager
{
	list <Brick> bricks;//avaliar com vetor- avaliado. nah
	int linhas_mapa;
	int colunas_mapa;

	public:
		Brick_Manager(int linhas_mapa, int colunas_mapa);
		void criar_bricks(int largura_total, int y_inicial);
		void limpar_bricks();
		int numero_bricks() const;
		bool remover_brick(int x, int y);
		const list <Brick>& todos_bricks()const;
		int colunas_mapa_atuais() const;
		int linhas_mapa_atuais() const;
};