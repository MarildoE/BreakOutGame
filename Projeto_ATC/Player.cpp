#include "Player.h"

Player::Player(string nome, int pontos, int vidas) : nome(nome), pontos(pontos), vidas(vidas)
{
	//vazio;
}
string Player::nome_atual() const
{
	return nome;
}
int Player::pontos_atuais() const
{
	return pontos;
}
int Player::vidas_restantes() const
{
	return vidas;
}
void Player::adiciona_pontos(int p_i)
{
	pontos = pontos + p_i;
}
void Player::perde_vida()
{
	if (vidas > 0)
	{
		vidas--;
	}
}
bool Player::jogador_vivo() const
{
	if (vidas > 0)
	{
		return true;
	}
}