# include <unistd.h>
# include <stdio.h>
# include <string.h>
# include <stdlib.h>

int valid(int *board, int row, int col)
{
    int i = 0;
    while (i < row)
    {
        if (col == board[i] || (board[i] - col == i - row) || (board[i] - col == row - i))
            return(0);
        i++;
    }
    return (1);
}

void solve (int size, int *board, int row)
{
    int col;
    if (row == size)
    {
        int i = 0;
        while (i < size)
        {
            printf("%d", board[i]);
            if (i < size - 1)
                printf (" ");
            i++;
        }
        printf("\n");
        return;
    }
    col = 0;
    while (col < size)
    {
        if (valid(board, row, col))
        {
            board[row] = col;
            solve(size, board, row + 1);
        }
        col++;
    }
}

int main (int argc, char **argv)
{
    int *board;
    int size;

    if (argc != 2)
        return (1);
    size = atoi(argv[1]);
    if (size <= 0)
        return (1);
    board = calloc(size, sizeof(int));
    if (!board)
        return(1);
    solve(size, board, 0);
    free(board);
    return(0);
}