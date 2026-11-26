#include <stdio.h>
#include <stdlib.h>

void iniciar(char tabuleiro[3][3]);
void mostrar(char tabuleiro[3][3]);
char vencedor(char tabuleiro[3][3]);
int cheio(char tabuleiro[3][3]);
int jogar(char tabuleiro[3][3]);
void computador(char tabuleiro[3][3]);
int minimax(char tabuleiro[3][3], int nivel, int max);
void mostrarPlacar(int vitorias, int derrotas, int empates);
void jogarRodada(int *vitorias, int *derrotas, int *empates);

void iniciar(char tabuleiro[3][3]) {
	int linha, coluna;

	for (linha = 0; linha < 3; linha++) {
		for (coluna = 0; coluna < 3; coluna++) {
			tabuleiro[linha][coluna] = ' ';
		}
	}
}

void mostrar(char tabuleiro[3][3]) {
	int linha, coluna;

	printf("\n");

	for (linha = 0; linha < 3; linha++) {
		for (coluna = 0; coluna < 3; coluna++) {
			printf(" %c ", tabuleiro[linha][coluna]);

			if (coluna < 2) {
				printf("|");
			}
		}

		printf("\n");

		if (linha < 2) {
			printf("---+---+---\n");
		}
	}

	printf("\n");
}

char vencedor(char tabuleiro[3][3]) {
	int i;

	for (i = 0; i < 3; i++) {
		if (tabuleiro[i][0] == tabuleiro[i][1] &&
		        tabuleiro[i][1] == tabuleiro[i][2] &&
		        tabuleiro[i][0] != ' ') {
			return tabuleiro[i][0];
		}
	}

	for (i = 0; i < 3; i++) {
		if (tabuleiro[0][i] == tabuleiro[1][i] &&
		        tabuleiro[1][i] == tabuleiro[2][i] &&
		        tabuleiro[0][i] != ' ') {
			return tabuleiro[0][i];
		}
	}

	if (tabuleiro[0][0] == tabuleiro[1][1] &&
	        tabuleiro[1][1] == tabuleiro[2][2] &&
	        tabuleiro[0][0] != ' ') {
		return tabuleiro[0][0];
	}

	if (tabuleiro[0][2] == tabuleiro[1][1] &&
	        tabuleiro[1][1] == tabuleiro[2][0] &&
	        tabuleiro[0][2] != ' ') {
		return tabuleiro[0][2];
	}

	return ' ';
}

int cheio(char tabuleiro[3][3]) {
	int linha, coluna;

	for (linha = 0; linha < 3; linha++) {
		for (coluna = 0; coluna < 3; coluna++) {
			if (tabuleiro[linha][coluna] == ' ') {
				return 0;
			}
		}
	}

	return 1;
}

int jogar(char tabuleiro[3][3]) {
	int posicao, linha, coluna;

	while (1) {
		printf("Escolha uma posicao (1 a 9): ");

		if (scanf("%d", &posicao) != 1) {
			printf("Digite um numero valido!\n");

			while (getchar() != '\n');

			continue;
		}

		if (posicao < 1 || posicao > 9) {
			printf("Essa posicao nao existe!\n");
			continue;
		}

		linha = (posicao - 1) / 3;
		coluna = (posicao - 1) % 3;

		if (tabuleiro[linha][coluna] != ' ') {
			printf("Essa casa ja esta ocupada. Tente outra!\n");
			continue;
		}

		tabuleiro[linha][coluna] = 'X';

		printf("Boa jogada! Vamos ver quanto tempo isso dura.\n");

		return 1;
	}
}

int minimax(char tabuleiro[3][3], int nivel, int max) {
	char resultado = vencedor(tabuleiro);

	if (resultado == 'O') {
		return 10 - nivel;
	}

	if (resultado == 'X') {
		return nivel - 10;
	}

	if (cheio(tabuleiro)) {
		return 0;
	}

	int linha, coluna;

	if (max) {
		int melhorPontos = -1000;

		for (linha = 0; linha < 3; linha++) {
			for (coluna = 0; coluna < 3; coluna++) {
				if (tabuleiro[linha][coluna] == ' ') {
					tabuleiro[linha][coluna] = 'O';

					int pontos = minimax(tabuleiro, nivel + 1, 0);

					tabuleiro[linha][coluna] = ' ';

					if (pontos > melhorPontos) {
						melhorPontos = pontos;
					}
				}
			}
		}

		return melhorPontos;

	} else {
		int melhorPontos = 1000;

		for (linha = 0; linha < 3; linha++) {
			for (coluna = 0; coluna < 3; coluna++) {
				if (tabuleiro[linha][coluna] == ' ') {
					tabuleiro[linha][coluna] = 'X';

					int pontos = minimax(tabuleiro, nivel + 1, 1);

					tabuleiro[linha][coluna] = ' ';

					if (pontos < melhorPontos) {
						melhorPontos = pontos;
					}
				}
			}
		}

		return melhorPontos;
	}
}

void computador(char tabuleiro[3][3]) {
	int linha, coluna;
	int melhorPontos = -1000;
	int melhorLinha = -1, melhorColuna = -1;

	printf("\nComputador: Deixe-me pensar um pouco...\n");
	printf("Computador: Interessante. Voce realmente tentou.\n");

	for (linha = 0; linha < 3; linha++) {
		for (coluna = 0; coluna < 3; coluna++) {
			if (tabuleiro[linha][coluna] == ' ') {
				tabuleiro[linha][coluna] = 'O';

				int pontos = minimax(tabuleiro, 0, 0);

				tabuleiro[linha][coluna] = ' ';

				if (pontos > melhorPontos) {
					melhorPontos = pontos;
					melhorLinha = linha;
					melhorColuna = coluna;
				}
			}
		}
	}

	if (melhorLinha != -1) {
		tabuleiro[melhorLinha][melhorColuna] = 'O';

		printf("Computador: Escolhi a posicao %d.\n",
		       melhorLinha * 3 + melhorColuna + 1);

		printf("Computador: Voce pode continuar tentando.\n");
	}
}

void mostrarPlacar(int vitorias, int derrotas, int empates) {
	printf("\n========== PLACAR ==========\n");
	printf("Vitorias do jogador: %d\n", vitorias);
	printf("Vitorias do computador: %d\n", derrotas);
	printf("Empates: %d\n", empates);
	printf("============================\n");
}

void jogarRodada(int *vitorias, int *derrotas, int *empates) {
	char tabuleiro[3][3];
	char resultado;

	iniciar(tabuleiro);

	printf("\nComputador: Mais uma partida? Que persistencia...\n");

	while (1) {
		mostrar(tabuleiro);

		jogar(tabuleiro);

		resultado = vencedor(tabuleiro);

		if (resultado == 'X') {
			mostrar(tabuleiro);
			printf("Voce venceu! Essa eu nao esperava.\n");
			(*vitorias)++;
			break;
		}

		if (cheio(tabuleiro)) {
			mostrar(tabuleiro);
			printf("Empate! Pelo menos voce nao perdeu.\n");
			(*empates)++;
			break;
		}

		computador(tabuleiro);

		resultado = vencedor(tabuleiro);

		if (resultado == 'O') {
			mostrar(tabuleiro);
			printf("\nComputador venceu!\n");
			printf("EU SOU INEVITAVEL.\n");
			(*derrotas)++;
			break;
		}

		if (cheio(tabuleiro)) {
			mostrar(tabuleiro);
			printf("Empate! Voce conseguiu adiar o inevitavel.\n");
			(*empates)++;
			break;
		}
	}
}

int main() {
	int opcao;
	int vitorias = 0, derrotas = 0, empates = 0;

	do {
		printf("\n========== JOGO DA VELHA ==========\n");
		printf("1 - Jogar\n");
		printf("2 - Mostrar placar\n");
		printf("3 - Sair\n");
		printf("Escolha uma opcao: ");

		if (scanf("%d", &opcao) != 1) {
			printf("Opcao invalida!\n");

			while (getchar() != '\n');

			continue;
		}

		switch (opcao) {
		case 1:
			jogarRodada(&vitorias, &derrotas, &empates);
			break;

		case 2:
			mostrarPlacar(vitorias, derrotas, empates);
			break;

		case 3:
			printf("Encerrando o jogo... Ate a proxima derrota.\n");
			break;

		default:
			printf("Opcao invalida!\n");
		}

	} while (opcao != 3);

	mostrarPlacar(vitorias, derrotas, empates);

	return 0;
}