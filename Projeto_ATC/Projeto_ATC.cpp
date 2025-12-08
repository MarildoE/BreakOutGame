#include <curses.h>
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <list>
#include "Player_PDC.h"
#include "Paddle_PDC.h"

//main
int main()
{
/*
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	curs_set(0);

	// Criar paddle
	Paddle paddle(7);
	Paddle_PDC paddle_ui(paddle);

	// Inicializar com tamanho atual do terminal
	paddle_ui.inicializar(COLS, LINES);

	// Desenhar
	clear();
	mvprintw(0, 0, "=== TESTE PADDLE ===");
	mvprintw(1, 0, "Use LEFT/RIGHT para mover");
	mvprintw(2, 0, "Q para sair");
	refresh();

	paddle_ui.desenhar_paddle();
	refresh();

	// Loop simples
	bool executando = true;
	while (executando)
	{
		int tecla = getch();

		switch (tecla)
		{
		case KEY_LEFT:
		case KEY_RIGHT:
			paddle_ui.processar_tecla(tecla, COLS);
			refresh();
			break;

		case 'q':
		case 'Q':
			executando = false;
			break;

		default:
			break;
		}
	}

	endwin();
	return 0;
*/
	P_Manager manager;
	Player_PDC graphics(manager);
	graphics.executar();
	return 0;
	
}












































































// TROCAR COUTS POR PRINTWS!!!!!!!!!!!!!!!!!!!!1
//USAR SCANW!!!!!!!!!!!!11
//USAR STRINGS
//opção de terminar o jogo
/*
using namespace std;

class Player
{
	string nome;
	int pontos;
	int vidas;

	list <Player> jogadores;

public:
	Player(const char* nome = "Atari", int pontos=0, int vidas = 3) : pontos(pontos), vidas(vidas) 
	{
		int i;
		for (i = 0; (i < 9 && nome[i] != '\0'); i++)
		{
			this->nome[i] = nome[i];
		}
		this->nome[i] = '\0';
	}
	int pontos_atuais(void) const
	{
		return pontos;
	}
	int vidas_atuais(void) const
	{
		return vidas;
	}
	string  nome_atual(void) const
	{
		return nome;
	}
	void novo_jogador(const char* nome)
	{
		Player jogador(nome, 0, 3);//score 0, lives 3 
		jogadores.push_back(jogador);
	}
	/*void output(void) const
	{
		cout << "\n" << endl;
		cout << "PLAYER: " << nome << "\n" << "SCORE: " << pontos << "\n" << "REMAINING LIVES: 3 OUT OF " << vidas << "\n" << endl;
	}
	void listar_jogadores(void) //nao pode ser const i guess
	{
		int i = 1;
		list <Player>::iterator it;
		for (it = jogadores.begin(); it != jogadores.end(); it++)
		{
			cout << i << "--";
			it->output(); // iterador é um "comando" que aponta para o "canal" onde esta o jogador
			cout << endl;
			i++;
		}
	}
	void atualizar_vidas(void) 
	{
		vidas = vidas - 1;
	}
	bool jogador_vivo(void) const
	{
		if (vidas > 0)
		{
			return true;
		}
		else
		{
			return false;//pack it up bozo
		}
	}
	void atualizar_pontos(int n_pontos)
	{
		pontos = pontos + n_pontos;
	}
	bool apagar_jogador(int n)
	{
		if (n<1 || n> jogadores.size())
		{
			return false;
		}
		list <Player>::iterator it = jogadores.begin();
		int i = 1;
		while (it != jogadores.end())
		{
			if (i == n)
			{
				jogadores.erase(it);
				return true;
			}
			i++;
			it++;
		}
		return false;
	}
	bool atualizar_vidas_jogador(int n)
	{
		if (n<1 || n> jogadores.size())
		{
			return false;
		}
		int i = 1;
		list <Player>::iterator it;
		it = jogadores.begin();
		while (it != jogadores.end())
		{
			if (i == n)
			{
				it->atualizar_vidas();
				return true;
			}
			i++;
			it++;

		}
		return false;
	}
	bool atualizar_pontos_jogador(int n, int p)
	{
		if (n<1 || n> jogadores.size())
		{
			return false;
		}
		int i = 1;
		list <Player>::iterator it;
		it = jogadores.begin();
		while (it != jogadores.end())
		{
			if (i == n)
			{
				it->atualizar_pontos(p);
				return true;
			}
			i++;
			it++;

		}
		return false;
	}
	bool jogador_ainda_vivo(int n)
	{
		if (n<1 || n> jogadores.size())
		{
			return false;
		}
		int i = 1;
		list <Player>::iterator it;
		it = jogadores.begin();
		while (it != jogadores.end())
		{
			if (i == n)
			{
				if (vidas > 0);
				return true;
			}
			else
			{
				return false;
			}
			i++;
			it++;

		}
		return false;
	}
	void nuke_lista(void)
	{
		jogadores.clear(); //the nuclear option
	}

};

class Players_PDC: public Player
{
	int opcao_selecionada;
	const char* main_menu[4]; // MUDAR PARA STRING

public:
	Players_PDC(const char* nome) : Player(nome)
	{
		//Atari por defeito
		opcao_selecionada = 0;
		main_menu[0] = "1--Novo Jogador\n";
		main_menu[1] = "2--Todos os jogadores\n";
		main_menu[2] = "3--Apagar jogador\n";
		main_menu[3] = "4--NUKE IT\n";
	}
	void init_curses(void) const
	{
		initscr();
		cbreak();
		noecho();
		keypad(stdscr, TRUE);
		curs_set(0);

		//nao esquecer endwin(); no fim da main
	}
	int navegador()
	{
		int k;
		while ((k == getch()))
		{
			switch (k)
			{
				case KEY_UP:
				{
					opcao_selecionada--;
					if (opcao_selecionada < 0)
					{
						opcao_selecionada = 4;
					}
				}
				case KEY_DOWN:
				{
					opcao_selecionada++;
					if (opcao_selecionada > 4)
					{
						opcao_selecionada = 0;
					}
				}
				case 10: //ENTER
				{
					return opcao_selecionada + 1;
				}
				default:
				{
					break;
				}
					
			}
		}
		return 0;
	}
	void execute_opcao(int opt)
	{
		clear();
		switch (opt)
		{
			case 1:
			{
				char nome[10];
				printw("NOVO JOGADOR\n");
				printw("INTRODUZIR NOME, MAX 9 CARACTERES:\n");
				getnstr(nome, 9);
				novo_jogador(nome);
				printw("%s adicionado com sucesso!\n", nome);
				break;
			}
			case 2:
			{
				printw("TODOS OS JOGADORES\n");

				break;
			}



		}
	}
	void menu(void)
	{
		int i;
		printw("BREAKOUT\n");
		for (i = 0; i <= 4; i++)
		{
			if (i == opcao_selecionada)
			{
				printw("----%s----\n", main_menu[i]);
			}
			
		}

	}
};


*/


/*
int main()
{
	Player manage_jogadores;
	int escolha = 0;

	do
	{
		cout << "----BREAKOUT MENU----(PH)\n" << endl;
		cout << "-------------------------\n" << endl;
		cout << "1---Novo jogador\n" << endl;
		cout << "2---Todos os jogadores\n" << endl;
		cout << "3---Apagar jogador\n" << endl;
		cout << "4---CLEAN SLATE PROTOCOL\n" << endl;

		cout << "---DEBUGGING ONLY---\n" << endl;
		cout << "5---Testing life system\n" << endl;
		cout << "6---Score updater\n" << endl;
		cout << "7---game still running or nah?\n" << endl;
		cout << "8---UPDATE LIVES\n" << endl;

		cin >> escolha;

		switch (escolha)
		{
		case 1:
		{
			cout << "Novo jogador, ready to breakout: \n";
			cout << "Introduz o teu nome (9): " << endl;
			char nome[10];
			//fgets(nome, 10, stdin); //nao consegui limpar o buffer 
			cin.ignore(); //limpar o buffer ou da brick do programa
			cin.getline(nome, 10);
			manage_jogadores.novo_jogador(nome);
			cout << "Validado!\n" << endl;
			cout << "Bem vindo " << nome << ", ready to breakout?" << endl;
			break;
		}
		case 2:
		{
			cout << "---PLAYERS CURRENTLY BREAKING OUT----\n" << endl;
			manage_jogadores.listar_jogadores();
			break;
		}
		case 3:
		{
			int n_j;
			cout << "---SEND PLAYER TO THE SHADOW REALM---\n" << endl;
			cout << "Introduz numero do utilizado: \n" << endl;
			cin >> n_j;
			if (manage_jogadores.apagar_jogador(n_j))
			{
				cout << "Jogador" << n_j << "sent to the shadow realm\n" << endl;
			}
			else
			{
				cout << "INDEX INVALID\n" << endl;
			}
			break;
		}
		case 4:
		{
			manage_jogadores.nuke_lista();
			cout << "ALL PLAYERS HAVE BEEN NEUTRALIZED\n" << endl;
			cout << "They died screaming...\n" << endl;
			break;
		}
		case 5:
		{
			int n_j_5;
			cout << "Testing life system\n" << endl;
			cout << "Introduz numero do utilizador se esta vivo ou nao: \n" << endl;
			cin >> n_j_5;
			if (manage_jogadores.jogador_ainda_vivo(n_j_5)==TRUE)
			{
				cout << "Jogador "<< n_j_5 << "ainda vivo\n" << endl;
			}
			else
			{
				cout << "Brother done got sent to the Maker\n" << endl;
			}
			break;
		}
		case 6:
		{ 
			int n_j_6;
			int p_6;
			cout << "Score updater\n" << endl;
			cout << "Introduz numero do utilizador se esta vivo ou nao: \n" << endl;
			cin >> n_j_6;
			cout << "Introduz numero de pontos a adicionar: \n" << endl;
			cin >> p_6;
			if (manage_jogadores.atualizar_pontos_jogador(n_j_6, p_6))
			{
				cout << "Jogador " << n_j_6 << "possui atualmente" << manage_jogadores.pontos_atuais() << endl;
			}
			else
			{
				cout << "ERRO\n" << endl;
			}
			break;
		}
		case 7:
		{
			int n_j_7;
			cout << "IS GAME STILL RUNNING?\n" << endl;
			cout << "Introduz numero do utilizador se esta vivo ou nao: \n" << endl;
			cin >> n_j_7;
			if (manage_jogadores.jogador_ainda_vivo(n_j_7) == FALSE)
			{
				cout << "player dead, game over brother" << endl;
			}
			else
			{
				cout << "Player still alive but they getting they ass beat\n" << endl;
			}
			break;
		}
		case 8:
			int n_j_8;
			cout << "Testing if lives decrement\n" << endl;
			cout << "introduz numero do jogador para decrementar vidas\n" << endl;
			cin >> n_j_8;
			manage_jogadores.atualizar_vidas_jogador(n_j_8);
			break;
		default:
		{
			cout << "INVALID CHOICE\n" << endl;
		}


		}
	} while (escolha > 0 && escolha <= 7);
}
*/



































/* THE SHADOW REALM
void draw_header(WINDOW* header, int x, int y)
{
	wclear(header);
	mvwprintw(header, 0 ,0, "Object coordinates(in main window): (%d, %d)", x, y);
	wrefresh(header);
}
void draw_object(WINDOW* win, int x, int y)
{
	wclear(win);
	mvwprintw(win, y, x, "XXXXXXXXXXXXXXXXXXXXXXX");

	wrefresh(win);
}
int main()
{
	initscr();
	noecho();
	cbreak();
	keypad(stdscr, true);

	int header_height = 2;

	WINDOW* header = newwin(header_height, COLS, 0, 0);
	WINDOW* main_win = newwin(LINES - header_height, COLS, header_height, 0);
	keypad(main_win, TRUE);

	int x = COLS / 2;
	int y = LINES / 2;

	int ch = 0;

	while (ch != 'q')
	{
		draw_header(header, x, y);
		draw_object(main_win, x, y);

		ch = wgetch(main_win);

		switch (ch)
		{
			case KEY_UP:
			{
				if (y > 0)
				{
					y--;
				}
				break;
			}
			case KEY_DOWN:
			{
				if (y < LINES - 1)
				{
					y++;
				}
				break;
			}
			case KEY_LEFT:
			{
				if (x > 0)
				{
					x--;
				}
				break;
			}
			case KEY_RIGHT:
			{
				if (x < COLS - 1)
				{
					x++;
				}
				break;
			}
		}
	
	}
	delwin(header);
	delwin(main_win);
	endwin();
	return 0;
}



int main()
{
	initscr();
	noecho();
	cbreak();
	keypad(stdscr, true);

	mouse_on(ALL_MOUSE_EVENTS);

	curs_set(0);

	int x = 0, y = 0;

	int ch = 0;

	while (ch != 'q')
	{
		ch = getch();

		if (ch == KEY_MOUSE && request_mouse_pos() == OK)
		{
			if (MOUSE_MOVED)
			{
				mvaddch(y, x, ' ');
				x = MOUSE_X_POS;
				y = MOUSE_Y_POS;
				mvaddch(y, x, 'O');
				refresh();
			}
		}
	}
	endwin();
	return 0;
}
*/