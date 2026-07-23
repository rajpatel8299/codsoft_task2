#include <stdio.h>
#include <limits.h>

char board[9];

// Structure to return best score and move from minimax
typedef struct {
    int score;
    int position;
} Move;

// Initialize board with empty spaces
void init_board() {
    for (int i = 0; i < 9; i++) {
        board[i] = ' ';
    }
}

// Display the current state of the board
void print_board() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", board[i * 3], board[i * 3 + 1], board[i * 3 + 2]);
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

// Display board positions mapping (0-8)
void print_indices() {
    printf("Position map:\n");
    for (int i = 0; i < 3; i++) {
        printf(" %d | %d | %d \n", i * 3, i * 3 + 1, i * 3 + 2);
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

// Check if player ('X' or 'O') has won
int is_winner(char b[], char player) {
    int win_conditions[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Rows
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Columns
        {0, 4, 8}, {2, 4, 6}             // Diagonals
    };

    for (int i = 0; i < 8; i++) {
        if (b[win_conditions[i][0]] == player &&
            b[win_conditions[i][1]] == player &&
            b[win_conditions[i][2]] == player) {
            return 1;
        }
    }
    return 0;
}

// Check if no empty spots are left
int is_board_full(char b[]) {
    for (int i = 0; i < 9; i++) {
        if (b[i] == ' ') return 0;
    }
    return 1;
}

// Minimax algorithm core function
Move minimax(char b[], int depth, int is_maximizing) {
    Move best_move;
    best_move.position = -1;

    // Terminal states evaluation
    if (is_winner(b, 'O')) {
        best_move.score = 10 - depth;
        return best_move;
    }
    if (is_winner(b, 'X')) {
        best_move.score = -10 + depth;
        return best_move;
    }
    if (is_board_full(b)) {
        best_move.score = 0;
        return best_move;
    }

    if (is_maximizing) {
        best_move.score = INT_MIN;
        for (int i = 0; i < 9; i++) {
            if (b[i] == ' ') {
                b[i] = 'O'; // Make move
                Move sim_move = minimax(b, depth + 1, 0);
                b[i] = ' '; // Undo move

                if (sim_move.score > best_move.score) {
                    best_move.score = sim_move.score;
                    best_move.position = i;
                }
            }
        }
    } else {
        best_move.score = INT_MAX;
        for (int i = 0; i < 9; i++) {
            if (b[i] == ' ') {
                b[i] = 'X'; // Make move
                Move sim_move = minimax(b, depth + 1, 1);
                b[i] = ' '; // Undo move

                if (sim_move.score < best_move.score) {
                    best_move.score = sim_move.score;
                    best_move.position = i;
                }
            }
        }
    }

    return best_move;
}

int main() {
    init_board();
    
    printf("===================================\n");
    printf(" Welcome to Tic-Tac-Toe vs AI (C) \n");
    printf("===================================\n");
    printf("You are 'X' and the AI is 'O'.\n\n");
    
    print_indices();

    while (1) {
        // --- Human Turn ---
        int human_move = -1;
        while (1) {
            printf("Choose your move (0-8): ");
            if (scanf("%d", &human_move) == 1 && human_move >= 0 && human_move <= 8 && board[human_move] == ' ') {
                break;
            }
            printf("Invalid move or spot already taken! Try again.\n");
            // Clear input buffer to prevent infinite loops on non-integer inputs
            while (getchar() != '\n'); 
        }

        board[human_move] = 'X';
        print_board();

        if (is_winner(board, 'X')) {
            printf("Congratulations! You won!\n");
            break;
        }
        if (is_board_full(board)) {
            printf("It's a draw!\n");
            break;
        }

        // --- AI Turn ---
        printf("AI is thinking...\n");
        Move ai_move = minimax(board, 0, 1);
        board[ai_move.position] = 'O';

        printf("AI plays at position %d:\n", ai_move.position);
        print_board();

        if (is_winner(board, 'O')) {
            printf("The AI won! Better luck next time.\n");
            break;
        }
        if (is_board_full(board)) {
            printf("It's a draw!\n");
            break;
        }
    }

    return 0;
}