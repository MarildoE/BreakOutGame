#pragma once
#include "Player.h"
#include <list>

class P_Manager
{
	list <Player> jogadores;

	public:
		void adicionar_jogador(string nome);
		bool remove_jogador(int index);//index 1;
		bool atualizar_pontos(int index, int p_inc);
		bool atualizar_vidas(int index);
		list<Player> todos_os_jogadores() const;
		Player& consultar_jogador(int index);
		int jogadores_ativos() const;
		void cleanup();//THE NUKE
};
