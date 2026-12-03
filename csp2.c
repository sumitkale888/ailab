
#include <stdio.h>

#define SIZE 4
#define EMPTY '.'
#define MAX_DEPTH 6

char board[SIZE][SIZE];

// Display board
void display()
{
    printf("\n");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf(" %c ", board[i][j]);
        }
        printf("\n");
    }

    printf(" 1  2  3  4\n");
}

// Check winner
char checkWinner()
{
    // Horizontal
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j <= SIZE - 3; j++)
        {
            if (board[i][j] != EMPTY &&
                board[i][j] == board[i][j+1] &&
                board[i][j] == board[i][j+2])
                return board[i][j];
        }
    }

    // Vertical
    for (int i = 0; i <= SIZE - 3; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] != EMPTY &&
                board[i][j] == board[i+1][j] &&
                board[i][j] == board[i+2][j])
                return board[i][j];
        }
    }

    // Diagonal
    for (int i = 0; i <= SIZE - 3; i++)
    {
        for (int j = 0; j <= SIZE - 3; j++)
        {
            if (board[i][j] != EMPTY &&
                board[i][j] == board[i+1][j+1] &&
                board[i][j] == board[i+2][j+2])
                return board[i][j];
        }
    }

    // Reverse diagonal
    for (int i = 0; i <= SIZE - 3; i++)
    {
        for (int j = 2; j < SIZE; j++)
        {
            if (board[i][j] != EMPTY &&
                board[i][j] == board[i+1][j-1] &&
                board[i][j] == board[i+2][j-2])
                return board[i][j];
        }
    }

    return EMPTY;
}

// Check draw
int isFull()
{
    for (int j = 0; j < SIZE; j++)
    {
        if (board[0][j] == EMPTY)
            return 0;
    }

    return 1;
}

// Drop piece into column
int makeMove(int col, char player)
{
    if (col < 0 || col >= SIZE)
        return 0;

    for (int i = SIZE - 1; i >= 0; i--)
    {
        if (board[i][col] == EMPTY)
        {
            board[i][col] = player;
            return 1;
        }
    }

    return 0;
}

// Undo move
void undoMove(int col)
{
    for (int i = 0; i < SIZE; i++)
    {
        if (board[i][col] != EMPTY)
        {
            board[i][col] = EMPTY;
            return;
        }
    }
}

// Evaluate board
int evaluate()
{
    char winner = checkWinner();

    if (winner == 'X')
        return 100;

    if (winner == 'O')
        return -100;

    return 0;
}

// Minimax algorithm
int minimax(int depth, int isMax,
            int alpha, int beta)
{
    int score = evaluate();

    if (score == 100 || score == -100)
        return score;

    if (isFull() || depth == 0)
        return score;

    // MAX player (X)
    if (isMax)
    {
        int best = -10000;

        for (int col = 0; col < SIZE; col++)
        {
            if (makeMove(col, 'X'))
            {
                int value = minimax(depth - 1, 0,
                                    alpha, beta);

                undoMove(col);

                if (value > best)
                    best = value;

                if (best > alpha)
                    alpha = best;

                if (beta <= alpha)
                    break;
            }
        }

        return best;
    }

    // MIN player (O)
    else
    {
        int best = 10000;

        for (int col = 0; col < SIZE; col++)
        {
            if (makeMove(col, 'O'))
            {
                int value = minimax(depth - 1, 1,
                                    alpha, beta);

                undoMove(col);

                if (value < best)
                    best = value;

                if (best < beta)
                    beta = best;

                if (beta <= alpha)
                    break;
            }
        }

        return best;
    }
}

// Find best move for MAX
int findBestMove()
{
    int bestValue = -10000;
    int bestCol = -1;

    for (int col = 0; col < SIZE; col++)
    {
        if (makeMove(col, 'X'))
        {
            int moveValue = minimax(
                MAX_DEPTH - 1, 0, -10000, 10000
            );

            undoMove(col);

            if (moveValue > bestValue)
            {
                bestValue = moveValue;
                bestCol = col;
            }
        }
    }

    return bestCol;
}

int main()
{
    int col;

    // Initialize board
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            board[i][j] = EMPTY;
        }
    }

    printf("CONNECT 3 GAME\n");
    printf("Computer = X (MAX)\n");
    printf("You = O (MIN)\n");

    while (1)
    {
        display();

        // Computer turn
        printf("\nComputer (X) is thinking...\n");

        int bestCol = findBestMove();

        if (bestCol == -1)
            break;

        makeMove(bestCol, 'X');

        if (checkWinner() == 'X')
        {
            display();
            printf("\nComputer Wins!\n");
            return 0;
        }

        if (isFull())
            break;

        display();

        // User turn
        printf("\nEnter column (1-4): ");
        scanf("%d", &col);

        if (col < 1 || col > 4 ||
            !makeMove(col - 1, 'O'))
        {
            printf("Invalid column! Try again.\n");
            continue;
        }

        if (checkWinner() == 'O')
        {
            display();
            printf("\nYou Win!\n");
            return 0;
        }

        if (isFull())
            break;
    }

    display();

    printf("\nGame Draw!\n");

    return 0;
}
