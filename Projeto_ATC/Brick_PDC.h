#pragma once
#include "Brick_Manager.h"

using namespace std;

class Brick_PDC : public Brick_Manager
{
	//
	public:
		Brick_PDC(int linhas_mapa, int colunas_mapa);
		void desenhar_todos()const;
		void desenhar_brick(const Brick& brick) const;
		void apagar_brick(const Brick& brick) const;
		//bool remove(int x, int y);//quando tiver colisãp
};