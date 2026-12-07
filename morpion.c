#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 3

/* Empty the board: ' ' means a free cell */
void init_board(char board[SIZE][SIZE])
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

/* Print the board; free cells show their number (1 to 9) */
void print_board(char board[SIZE][SIZE])
{
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf(" ");
        for (int j = 0; j < SIZE; j++) {
            char c = board[i][j];
            if (c == ' ')
                c = (char)('1' + i * SIZE + j);
            printf(" %c ", c);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1)
            printf(" ---+---+---\n");
    }
    printf("\n");
}

/* Read an integer between min and max, ask again until the input is valid */
int read_number(const char *prompt, int min, int max)
{
    char buf[64];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof buf, stdin) == NULL) {
            printf("\nFin de la saisie. Au revoir !\n");
            exit(0);
        }
        if (strchr(buf, '\n') == NULL) {      /* line too long: discard the rest */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;
            printf("Saisie trop longue, recommencez.\n");
            continue;
        }
        value = strtol(buf, &end, 10);
        if (end == buf) {
            printf("Ce n'est pas un nombre, recommencez.\n");
            continue;
        }
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
            end++;
        if (*end != '\0') {
            printf("Saisie invalide, entrez uniquement un nombre.\n");
            continue;
        }
        if (value < min || value > max) {
            printf("Entrez un nombre entre %d et %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}

/* Return 1 if the player has lined up 3 symbols */
int has_won(char board[SIZE][SIZE], char player)
{
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;                          /* row */
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;                          /* column */
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;                              /* diagonal \ */
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1;                              /* diagonal / */
    return 0;
}

/* Ask a human player for a free cell */
void ask_move(char board[SIZE][SIZE], char player, int *row, int *col)
{
    char prompt[64];
    snprintf(prompt, sizeof prompt, "Joueur %c, choisissez une case (1-9) : ", player);

    while (1) {
        int n = read_number(prompt, 1, 9);
        *row = (n - 1) / SIZE;
        *col = (n - 1) % SIZE;
        if (board[*row][*col] == ' ')
            return;
        printf("Cette case est déjà occupée, choisissez-en une autre.\n");
    }
}

/* Bonus: find a free cell that makes the given player win */
static int find_winning_move(char board[SIZE][SIZE], char player, int *row, int *col)
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ') {
                board[i][j] = player;
                int wins = has_won(board, player);
                board[i][j] = ' ';
                if (wins) {
                    *row = i;
                    *col = j;
                    return 1;
                }
            }
    return 0;
}

/* Bonus: computer move (O): win if possible, else block X, else random */
void computer_move(char board[SIZE][SIZE], int *row, int *col)
{
    int free_cells[SIZE * SIZE];
    int count = 0;

    if (find_winning_move(board, 'O', row, col))
        return;
    if (find_winning_move(board, 'X', row, col))
        return;

    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                free_cells[count++] = i * SIZE + j;

    int k = free_cells[rand() % count];        /* count >= 1: the board is not full */
    *row = k / SIZE;
    *col = k % SIZE;
}

/* Play one full game. mode 1 = two players, mode 2 = versus computer (O) */
void play(int mode)
{
    char board[SIZE][SIZE];
    char player = 'X';                         /* X always starts */
    int moves = 0;
    int row, col;

    init_board(board);

    while (1) {
        print_board(board);

        if (mode == 2 && player == 'O') {
            computer_move(board, &row, &col);
            printf("L'ordinateur joue en case %d.\n", row * SIZE + col + 1);
        } else {
            ask_move(board, player, &row, &col);
        }

        board[row][col] = player;
        moves++;

        if (has_won(board, player)) {
            print_board(board);
            printf("Le joueur %c a gagné, bravo !\n", player);
            return;
        }
        if (moves == SIZE * SIZE) {
            print_board(board);
            printf("Match nul : la grille est pleine.\n");
            return;
        }
        player = (player == 'X') ? 'O' : 'X';
    }
}

int main(void)
{
    int mode, replay;

    srand((unsigned int)time(NULL));           /* seed once, for the bonus mode */

    printf("=== MORPION ===\n");
    do {
        printf("\n1. Deux joueurs\n2. Contre l'ordinateur\n");
        mode = read_number("Votre choix (1-2) : ", 1, 2);
        play(mode);
        replay = read_number("\nRejouer ? (1 = oui, 0 = non) : ", 0, 1);
    } while (replay == 1);

    printf("Merci d'avoir joué, à bientôt !\n");
    return 0;
}
