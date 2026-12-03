
#include <stdio.h>
#include <stdlib.h>

#define N 4

int board[N][N];

// Check whether queen can be placed
int isSafe(int row, int col)
{
    int i, j;

    // Check same column
    for (i = 0; i < row; i++)
    {
        if (board[i][col] == 1)
            return 0;
    }

    // Check upper left diagonal
    for (i = row - 1, j = col - 1;
         i >= 0 && j >= 0; i--, j--)
    {
        if (board[i][j] == 1)
            return 0;
    }

    // Check upper right diagonal
    for (i = row - 1, j = col + 1;
         i >= 0 && j < N; i--, j++)
    {
        if (board[i][j] == 1)
            return 0;
    }

    return 1;
}

// Backtracking function
int solveNQueens(int row)
{
    // All queens placed
    if (row == N)
        return 1;

    // Try each column
    for (int col = 0; col < N; col++)
    {
        if (isSafe(row, col))
        {
            board[row][col] = 1;

            if (solveNQueens(row + 1))
                return 1;

            // Backtracking
            board[row][col] = 0;
        }
    }

    return 0;
}

// Display chessboard
void display()
{
    printf("\nSolution:\n");

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == 1)
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

int main()
{
    if (solveNQueens(0))
    {
        printf("N Queens Solution Found!");
        display();
    }
    else
    {
        printf("No solution exists!");
    }

    return 0;
}
