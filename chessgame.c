#include <stdio.h>

void chessboard(char board[64])
{
    for (int piece = 0; piece < 64; piece++)
    {
        if (piece % 8 == 0)
        {
            printf("\n%d  ", 8 - (piece / 8));
        }
        printf("%c ", board[piece]);
    }
    printf("\n\n   a b c d e f g h\n\n");
}

// Returns 1 for White, 2 for Black, 0 for empty
int getColor(char piece)
{
    if (piece >= 'A' && piece <= 'Z') return 1;
    if (piece >= 'a' && piece <= 'z') return 2;
    return 0;
}

// Checks basic piece movement and path blocking
int canMove(char board[64], int position1, int position2)
{
    char piece = board[position1];
    char target = board[position2];
    int color1 = getColor(piece);
    int color2 = getColor(target);

    if (position1 == position2 || color1 == 0 || color1 == color2) return 0;

    int row1 = position1 / 8, col1 = position1 % 8;
    int row2 = position2 / 8, col2 = position2 % 8;
    int rowDiff = row2 - row1, colDiff = col2 - col1;

    int rowDist = rowDiff;
    if (rowDist < 0) rowDist = -rowDist;
    int colDist = colDiff;
    if (colDist < 0) colDist = -colDist;

    // Pawn
    if (piece == 'P' || piece == 'p')
    {
        int dir = 1, start = 1;
        if (color1 == 1)
        {
            dir = -1;
            start = 6;
        }
        if (colDiff == 0 && rowDiff == dir && target == '.') return 1;
        if (colDiff == 0 && row1 == start && rowDiff == 2 * dir && target == '.' && board[(row1 + dir) * 8 + col1] == '.') return 1;
        if (colDist == 1 && rowDiff == dir && target != '.') return 1;
        return 0;
    }

    // Knight & King
    if (piece == 'N' || piece == 'n') return (rowDist == 2 && colDist == 1) || (rowDist == 1 && colDist == 2);
    if (piece == 'K' || piece == 'k') return rowDist <= 1 && colDist <= 1;

    // Rook, Bishop, Queen
    int straight = (rowDiff == 0 || colDiff == 0);
    int diagonal = (rowDist == colDist);
    if ((piece == 'R' || piece == 'r') && !straight) return 0;
    if ((piece == 'B' || piece == 'b') && !diagonal) return 0;
    if ((piece == 'Q' || piece == 'q') && !straight && !diagonal) return 0;

    int rowStep = 0, colStep = 0;
    if (row2 > row1) rowStep = 1;
    if (row2 < row1) rowStep = -1;
    if (col2 > col1) colStep = 1;
    if (col2 < col1) colStep = -1;

    int r = row1 + rowStep, c = col1 + colStep;
    while (r != row2 || c != col2)
    {
        if (board[r * 8 + c] != '.') return 0;
        r = r + rowStep;
        c = c + colStep;
    }
    return 1;
}

// Checks if the current player's King is under attack
int isInCheck(char board[64], int turn)
{
    char king = 'k';
    if (turn == 1) king = 'K';

    int kingPos = 0;
    for (int i = 0; i < 64; i++)
    {
        if (board[i] == king) kingPos = i;
    }

    for (int i = 0; i < 64; i++)
    {
        if (getColor(board[i]) != 0 && getColor(board[i]) != turn)
        {
            if (canMove(board, i, kingPos) == 1) return 1;
        }
    }
    return 0;
}

// Checks if move is valid AND doesn't leave own King in check
int isLegal(char board[64], int position1, int position2, int turn)
{
    if (getColor(board[position1]) != turn || canMove(board, position1, position2) == 0) return 0;

    char saved = board[position2];
    board[position2] = board[position1];
    board[position1] = '.';

    int danger = isInCheck(board, turn);

    board[position1] = board[position2];
    board[position2] = saved;

    if (danger == 1) return 0;
    return 1;
}

void move(char board[64], int position1, int position2)
{
    char temp = board[position1];
    board[position2] = board[position1];
    board[position1] = '.';

    if (board[position2] == 'P' && position2 < 8) board[position2] = 'Q';
    if (board[position2] == 'p' && position2 >= 56) board[position2] = 'q';

    printf("%c moved\n", temp);
}

int main()
{
    enum Square {
        a8, b8, c8, d8, e8, f8, g8, h8, // 0 - 7   (Black's back rank)
        a7, b7, c7, d7, e7, f7, g7, h7, // 8 - 15  (Black's pawns)
        a6, b6, c6, d6, e6, f6, g6, h6, // 16 - 23
        a5, b5, c5, d5, e5, f5, g5, h5, // 24 - 31
        a4, b4, c4, d4, e4, f4, g4, h4, // 32 - 39
        a3, b3, c3, d3, e3, f3, g3, h3, // 40 - 47
        a2, b2, c2, d2, e2, f2, g2, h2, // 48 - 55 (White's pawns)
        a1, b1, c1, d1, e1, f1, g1, h1  // 56 - 63 (White's back rank)
    };

    char board[64] = {
        'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r',
        'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p',
        '.', '.', '.', '.', '.', '.', '.', '.',
        '.', '.', '.', '.', '.', '.', '.', '.',
        '.', '.', '.', '.', '.', '.', '.', '.',
        '.', '.', '.', '.', '.', '.', '.', '.',
        'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P',
        'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'
    };

    char from[3], to[3];
    int position1, position2;
    int turn = 1; // 1 = White, 2 = Black

    while (1)
    {
        chessboard(board);

        // Check if current player has any legal moves
        int hasMove = 0;
        for (int i = 0; i < 64; i++)
        {
            for (int j = 0; j < 64; j++)
            {
                if (isLegal(board, i, j, turn) == 1) hasMove = 1;
            }
        }

        int check = isInCheck(board, turn);
        if (hasMove == 0)
        {
            if (check == 1 && turn == 1) printf("CHECKMATE! Black wins!\n");
            if (check == 1 && turn == 2) printf("CHECKMATE! White wins!\n");
            if (check == 0) printf("STALEMATE! Draw.\n");
            break;
        }

        if (check == 1) printf("CHECK! ");
        if (turn == 1) printf("White's turn. ");
        if (turn == 2) printf("Black's turn. ");

        printf("enter move:(eg:e2 e4) or 'q q' to quit: ");
        scanf("%2s %2s", from, to);
        if (from[0] == 'q') break;

        if (from[0] < 'a' || from[0] > 'h' || from[1] < '1' || from[1] > '8' ||
            to[0] < 'a' || to[0] > 'h' || to[1] < '1' || to[1] > '8')
        {
            printf("Invalid square!\n");
            continue;
        }

        position1 = (8 - (from[1] - '0')) * 8 + (from[0] - 'a');
        position2 = (8 - (to[1] - '0')) * 8 + (to[0] - 'a');

        if (isLegal(board, position1, position2, turn) == 1)
        {
            move(board, position1, position2);
            if (turn == 1) turn = 2;
            else turn = 1;
        }
        else
        {
            printf("Invalid move!\n");
        }
    }

    return 0;
}
