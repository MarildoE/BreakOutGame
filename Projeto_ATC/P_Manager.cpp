#include "P_Manager.h"

void P_Manager::adicionar_jogador(string nome)
{
	Player novo_jogador(nome, 0, 3); //nome, 0 pontos, 3 vidas
	jogadores.push_back(novo_jogador);
}
bool P_Manager::remove_jogador(int index)
{
	if (index<1 || index>jogadores.size())//verificar se esta in range sempre
	{
		return false;
	}
	list <Player>::iterator it = jogadores.begin();
	int i;
	for (i = 1; i < index; i++)
	{
		it++;
	}
	jogadores.erase(it);
	return true;
}
bool P_Manager::atualizar_pontos(int index, int p_inc)
{
	if (index<1 || index>jogadores.size())
	{
		return false;
	}
	list <Player>::iterator it = jogadores.begin();
	int i;
	for (i = 1; i < index; i++)
	{
		it++;
	}
	it->adiciona_pontos(p_inc);
	return true;
}
bool P_Manager::atualizar_vidas(int index)
{
	if (index<1 || index>jogadores.size())
	{
		return false;
	}
	list <Player>::iterator it = jogadores.begin();
	int i;
	for (i = 1; i < index; i++)
	{
		it++;
	}
	it->perde_vida();
	return true;
}
list <Player> P_Manager::todos_os_jogadores()const
{
	return jogadores;
}
int P_Manager::jogadores_ativos()const
{
	return jogadores.size();
}
void P_Manager::cleanup()
{
	jogadores.clear();
}
Player& P_Manager::consultar_jogador(int index) 
{
	//validar no UI

	list <Player>::iterator it = jogadores.begin();

	for (int i = 1; i < index; i++) {
		it++;
	}
	return *it;
}