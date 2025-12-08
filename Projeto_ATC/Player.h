#pragma once
#include <string>

using namespace std;

class Player
{
	string nome;
	int pontos;
	int vidas;

	public:
		Player(string nome = "Atari", int pontos = 0, int vidas = 3);
		string nome_atual() const;
		int pontos_atuais() const;
		int vidas_restantes() const;
		void adiciona_pontos(int p_i); //p_i -- pontos incremento;
		void perde_vida();
		bool jogador_vivo()const;
};