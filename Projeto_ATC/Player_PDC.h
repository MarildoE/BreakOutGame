#pragma once
#include "P_Manager.h"
#include <curses.h>

class Player_PDC
{
	P_Manager& manager;
	int op_selecionada;
	string opcoes[6];//ALTERAR QUANDO TIVER MAIS OPÇÕES

	public:
		Player_PDC(P_Manager& pm);
		void iniciar_curses();
		void finalizar_curses();
		void mostrar_menu();
		int navegar_menu();
		void executar_opcao(int opcao);
		//display todas as opções
		void mostrar_novo_jogador();
		void mostrar_lista_jogadores();
		void mostrar_apagar_jogadores();
		void mostrar_clean_slate();
		void executar();
		void mostrar_jogo_breakout();
};