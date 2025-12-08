#include "Player_PDC.h"
#include "Paddle.h"
#include "Paddle_PDC.h"
#include "Brick_PDC.h"
#include "Brick_Manager.h"
#include "Ball_UI.h"
#include <chrono>
#include <thread>

Player_PDC::Player_PDC(P_Manager& pm) : manager(pm), op_selecionada(0)
{
	opcoes[0] = "1---Novo Jogador";
	opcoes[1] = "2--Listar Jogadores";
	opcoes[2] = "3--Apagar Jogador";
	opcoes[3] = "4--NUKE IT";
	opcoes[4] = "5--Sair";
	opcoes[5] = "6----JOGAR BREAKOUT----";
	//ADICIONAR MAIS OPÇOES 
}
void Player_PDC::iniciar_curses()
{
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	curs_set(0);
}
void Player_PDC::finalizar_curses()
{
	endwin();
}
void Player_PDC::mostrar_menu()
{
	clear();
	 
	attron(A_BOLD); //ligar negrito
	attron(A_BLINK); //ligar piscar
	printw("----BREAKOUT GAME------\n");
	attroff(A_BOLD); //desligar negrito
	attroff(A_BLINK); //desligar piscar
	
	int i;

	for (i = 0; i < 6; i++) //se adicionar escolhas mudar AQUI!!!
	{
		if (i == op_selecionada)
		{
			attron(A_REVERSE); //fundo branco na opçao selecionada
			printw("%s\n", opcoes[i].c_str());
			attroff(A_REVERSE);
		}
		else//opçoes nao selecionadas nao mudam de cor
		{
			printw("%s\n", opcoes[i].c_str());
		}
	}
	attron(A_BOLD);
	printw("Use UP / DOWN para navegar e ENTER para selecionar");
	attroff(A_BOLD);
	refresh();
}

int Player_PDC::navegar_menu()//MUDAR AQUI MAIS OPÇOES
{
	int tecla = getch();

	switch (tecla)
	{
		case KEY_UP:
		{
			op_selecionada--;
			if (op_selecionada < 0)
			{
				op_selecionada = 5;
			}
			return 0;
		}
		case KEY_DOWN:
		{
			op_selecionada++;
			if (op_selecionada > 5)
			{
				op_selecionada = 0;
			}
			return 0;
		}
		case 10: //tecla ENTER
		{
			return op_selecionada + 1; //compensar o inicio
		}
		default:
		{
			return 0;
		}

	}
}
void Player_PDC::mostrar_novo_jogador()
{
	echo();//convem ver o que estamos a escrever 

	printw("----NOVO JOGADOR----\n");
	printw("Nome com maximo de 9 caracters: ");
	char buffer[50];
	getnstr(buffer, 49);
	string nome(buffer);

	manager.adicionar_jogador(nome);
	printw("\n");
	printw("Jogador %s, adicionado com sucesso!", nome.c_str());
	noecho();

}

void Player_PDC::mostrar_lista_jogadores()
{
	printw("---------JOGADORES-----------\n");
	list <Player> jogadores = manager.todos_os_jogadores();

	if (jogadores.empty())
	{
		printw("Sem jogadores activos!\n");
	}

	int i = 1;
	list <Player>::iterator it;
	for (it = jogadores.begin(); it != jogadores.end(); it++)
	{
		printw("%d -- %s", i, it->nome_atual().c_str());

		if (it->jogador_vivo())
		{
			printw("Jogador Vivo\n");
		}
		else
		{
			printw("Game Over\n");
		}

		printw("Pontos: %d\n", it->pontos_atuais());
		printw("Vidas: %d de 3\n", it->vidas_restantes());

		i++;
	}

	printw("Jogadores activos: %d", manager.jogadores_ativos());
}

void Player_PDC::mostrar_apagar_jogadores()
{
	printw("---APAGAR JOGADOR----\n");

	if (manager.jogadores_ativos() == 0)
	{
		printw("Sem jogadores ativos para apagar!\n");
		return;
	}
	printw("Numero do jogador (1 a %d): ", manager.jogadores_ativos());
	int num;
	scanw("%d", &num);
	if (num<1 || num>manager.jogadores_ativos())
	{
		printw("Escolha invalida\n");
		return;
	}
	Player& jogador = manager.consultar_jogador(num);
	string nome_jogador = jogador.nome_atual();

	if (manager.remove_jogador(num))
	{
		printw("Jogador %s, numero %d foi removido", nome_jogador.c_str(), num);
		printw("\n");
	}
	else
	{
		printw("Erro\n");
	}
}
void Player_PDC::mostrar_clean_slate()
{
	printw("----CLEAN SLATE PROTOCOL----\n");

	if (manager.jogadores_ativos() == 0)
	{
		printw("Lista ja esta vazia\n");
		return;
	}

	printw("Esta operação remove todos os jogadores, atualemente %d jogadores ativos\n", manager.jogadores_ativos());
	printw("Premir S para eliminar\n");

	char choice;
	scanw("%c", &choice);

	if (choice == 'S' || choice == 's')
	{
		manager.cleanup();
		printw("Todos os jogadores foram eliminados. They died screaming\n");
	}
	else
	{
		printw("Operacao cancelada, they live...for now\n");
	}
}

void Player_PDC::executar_opcao(int opcao)
{
	switch (opcao)
	{
		case 1:
		{
			mostrar_novo_jogador();
			break;
		}
		case 2:
		{
			mostrar_lista_jogadores();
			break;
		}
		case 3:
		{
			mostrar_apagar_jogadores();
			break;
		}
		case 4:
		{
			mostrar_clean_slate();
			break;
		}
		case 5:
		{
			printw("A SAIR...\n");
			break;
		}
		case 6:
		{
			mostrar_jogo_breakout();
			break;
		}
		default:
		{
			printw("Escolha invalida\n");
			break;
		}
	}
	if (opcao != 5 && opcao!=6)
	{
		printw("Pressione qualquer tecla para continuar");
		refresh();
		getch();
	}
}
void Player_PDC::executar() //alterar aqui se adicionar mais opções
{
	iniciar_curses();
	int opcao;
	do
	{
		mostrar_menu();
		opcao = navegar_menu();

		if (opcao > 0 && opcao != 5)//NAO MEXER AQUI FIZ ASNEIRA E PERDI UMA HORA
		{
			executar_opcao(opcao);
		}
	} while (opcao != 5); //5 para sair

	finalizar_curses();
}
void Player_PDC::mostrar_jogo_breakout()//GAME LOOP ESTA AQUI
{
	clear();
	
	int points = 3 ;//Criei aqui para simular as vidas

	// Inicializar cores se o terminal suportar
	if (has_colors())
	{
		start_color();
		
		// Definir pares de cores (número, foreground, background)
		init_pair(1, COLOR_RED, COLOR_BLACK);       // Vermelho
		init_pair(2, COLOR_YELLOW, COLOR_BLACK);    // Amarelo
		init_pair(3, COLOR_GREEN, COLOR_BLACK);     // Verde
		init_pair(4, COLOR_CYAN, COLOR_BLACK);      // Ciano
		init_pair(5, COLOR_BLUE, COLOR_BLACK);      // Azul
		init_pair(6, COLOR_MAGENTA, COLOR_BLACK);   // Magenta
		init_pair(7, COLOR_WHITE, COLOR_BLACK);     // Branco
	}

	attron(A_BOLD);
	printw("-------BREAKOUT-----------\n");
	attroff(A_BOLD);
	
	printw("Paddle: seta esquerda ou direita para mover\n");
	printw("Q para sair\n");
	printw("Premir qualquer tecla para começar\n");
	refresh();
	getch();
	
	// Criar componentes do jogo
	Paddle_PDC paddle(10);
	paddle.inicializar(COLS, LINES);
	
	Brick_PDC bricks(4, 16);
	bricks.criar_bricks(COLS, 3);
	
	// Criar bola no centro inferior do ecrã
	Ball_UI bola(COLS / 2, LINES - 5, 1, -1, 1);
	
	clear();
	bricks.desenhar_todos();
	paddle.desenhar_paddle();
	bola.desenhar();
	refresh();
	
	bool game_on = true;
	nodelay(stdscr, TRUE); // getch() não bloqueia
	mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
	
	int frame_count = 0;
	const int ball_speed = 2; // A bola move a cada X frames
	
	while (game_on)
	{
		auto start = std::chrono::steady_clock::now();
		
		mvprintw(0, 0, "DEBUG: LEFT/RIGHT ou MOUSE para mover, Q para sair | Bricks: %d", bricks.numero_bricks());
		mvprintw(1, 0, "Bola: X=%d Y=%d | Paddle: X=%d Y=%d", 
			bola.pos_atualX(), bola.pos_atualY(), paddle.pos_x_atual(), paddle.pos_y_atual());
		
		// Processar TODOS os inputs disponíveis (esvaziar buffer)
		int input;
		while ((input = getch()) != ERR)
		{
			if (input == KEY_LEFT || input == KEY_RIGHT || input == KEY_MOUSE)
			{
				paddle.processar_input(input, COLS);
			}
			else if (input == 'q' || input == 'Q')
			{
				game_on = false;
				break;
			}
		}
		
		// Mover a bola apenas a cada X frames (controlar velocidade)
		frame_count++;
		if (frame_count >= ball_speed)
		{
			frame_count = 0;
			
			// Apagar posição antiga da bola
			bola.apagar();
			
			// Mover a bola
			bola.mover();
			
			int bola_x = bola.pos_atualX();
			int bola_y = bola.pos_atualY();
			
			bool colidiu_x = false;
			bool colidiu_y = false;
			
			// ========== COLISÕES COM PAREDES ==========
			// Parede esquerda ou direita
			if (bola_x <= 0 || bola_x >= COLS - 1)
			{
				bola.inverter_direcao_x();
				colidiu_x = true;
			}
			
			// Parede superior
			if (bola_y <= 2)
			{
				bola.inverter_direcao_y();
				colidiu_y = true;
			}
			
			// Parede inferior (perder vida)
			if (bola_y >= LINES - 1)
			{	
				bola.inverter_direcao_y();
				colidiu_y = true;
				points--;
			}

			if (points == 0) 
			{
				nodelay(stdscr, FALSE);
				clear();
				attron(A_BOLD | A_BLINK);
				mvprintw(LINES / 2, (COLS - 20) / 2, "PERDESTE");
				attroff(A_BOLD | A_BLINK);
				mvprintw(LINES / 2 + 2, (COLS - 30) / 2, "Pressiona qualquer tecla...");
				refresh();
				getch();
				game_on = false;
			}
			
			// ========== COLISÃO COM PADDLE ==========
			if (!colidiu_y) // Só verifica paddle se não colidiu com parede
			{
				int paddle_x = paddle.pos_x_atual();
				int paddle_y = paddle.pos_y_atual();
				int paddle_comp = paddle.comprimento_atual();
				
				// Verifica se a bola está na altura do paddle
				if (bola_y == paddle_y || bola_y == paddle_y - 1)
				{
					// Verifica se a bola está dentro da largura do paddle
					if (bola_x >= paddle_x && bola_x < paddle_x + paddle_comp)
					{
						bola.inverter_direcao_y();
						colidiu_y = true;
						
						// Efeito de ângulo: ajustar direção X baseado em onde a bola acertou
						int ponto_impacto = bola_x - paddle_x;
						int metade_paddle = paddle_comp / 2;
						
						// Se acertar na esquerda do paddle, vai para a esquerda
						if (ponto_impacto < metade_paddle && bola.direcao_atualX() > 0)
						{
							bola.inverter_direcao_x();
						}
						// Se acertar na direita do paddle, vai para a direita
						else if (ponto_impacto >= metade_paddle && bola.direcao_atualX() < 0)
						{
							bola.inverter_direcao_x();
						}
					}
				}
			}
			
			// ========== COLISÃO COM BRICKS ==========
			if (!colidiu_y) // Só verifica bricks se não colidiu com parede ou paddle
			{
				bool brick_destruido = bricks.remover_brick(bola_x, bola_y);
				
				if (brick_destruido)
				{
					// Inverter direção Y (bola bate e volta)
					bola.inverter_direcao_y();
					
					// Redesenhar tudo
					clear();
					bricks.desenhar_todos();
					paddle.desenhar_paddle();
					
					// TODO: Adicionar pontos ao jogador
				}
			}

			// Verificar vitória
			if (bricks.numero_bricks() == 0)
			{
				nodelay(stdscr, FALSE);
				clear();
				attron(A_BOLD | A_BLINK);
				mvprintw(LINES / 2, (COLS - 20) / 2, "PARABENS! VENCESTE!");
				attroff(A_BOLD | A_BLINK);
				mvprintw(LINES / 2 + 2, (COLS - 30) / 2, "Pressiona qualquer tecla...");
				refresh();
				getch();
				game_on = false;
			}
			
			// Desenhar bola na nova posição
			bola.desenhar();
		}
		
		refresh();
		
		// Controlar velocidade do jogo (~60 FPS para input suave)
		auto end = std::chrono::steady_clock::now();
		auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		int sleep_time = 16 - elapsed.count(); // ~60 FPS
		if (sleep_time > 0)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
		}
	}
	
	nodelay(stdscr, FALSE); // Restaurar modo bloqueante
	clear();
	printw("A sair...");
	refresh();
	std::this_thread::sleep_for(std::chrono::milliseconds(500));
}