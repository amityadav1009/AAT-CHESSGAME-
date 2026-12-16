#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
char board[8][8] = {
{'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
{'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
{'.', '.', '.', '.', '.', '.', '.', '.'},
{'.', '.', '.', '.', '.', '.', '.', '.'},
{'.', '.', '.', '.', '.', '.', '.', '.'},
{'.', '.', '.', '.', '.', '.', '.', '.'},
{'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
{'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
};
void printBoard() {
printf("\n    0 1 2 3 4 5 6 7  (Columns)\n");
printf("  +-----------------+\n");
for (int row = 0; row < 8; row++) {
printf("%d | ", row);
for (int col = 0; col < 8; col++) {
printf("%c ", board[row][col]);
}
printf("|\n");
}
printf("  +-----------------+\n\n");
}
int isPathClear(int r1, int c1, int r2, int c2) {
int rStep = (r2 > r1) ? 1 : ((r2 < r1) ? -1 : 0);
int cStep = (c2 > c1) ? 1 : ((c2 < c1) ? -1 : 0);
int currR = r1 + rStep;
int currC = c1 + cStep;
while (currR != r2 || currC != c2) {
if (board[currR][currC] != '.') {
return 0;
}
currR += rStep;
currC += cStep;
}
return 1;
}
int isValidMove(int r1, int c1, int r2, int c2, int isWhiteTurn) {
if (r1 < 0 || r1 > 7 || c1 < 0 || c1 > 7 || r2 < 0 || r2 > 7 || c2 < 0 || c2 > 7) {
return 0;
}
char piece = board[r1][c1];
char target = board[r2][c2];
if (piece == '.') return 0;
if (isWhiteTurn && !isupper(piece)) return 0;
if (!isWhiteTurn && !islower(piece)) return 0;
if (target != '.') {
if (isWhiteTurn && isupper(target)) return 0;
if (!isWhiteTurn && islower(target)) return 0;
}
int rDiff = abs(r2 - r1);
int cDiff = abs(c2 - c1);
switch (tolower(piece)) {
case 'p':
if (isWhiteTurn) {
if (c1 == c2 && r2 == r1 - 1 && target == '.') return 1;
if (c1 == c2 && r1 == 6 && r2 == 4 && target == '.' && board[5][c1] == '.') return 1;
if (cDiff == 1 && r2 == r1 - 1 && target != '.') return 1;
} else {
if (c1 == c2 && r2 == r1 + 1 && target == '.') return 1;
if (c1 == c2 && r1 == 1 && r2 == 3 && target == '.' && board[2][c1] == '.') return 1;
if (cDiff == 1 && r2 == r1 + 1 && target != '.') return 1;
}
return 0;

case 'r':
if (r1 == r2 || c1 == c2) {
return isPathClear(r1, c1, r2, c2);
}
return 0;
case 'n':
if ((rDiff == 2 && cDiff == 1) || (rDiff == 1 && cDiff == 2)) {
return 1;
}
return 0;
case 'b':
if (rDiff == cDiff) {
return isPathClear(r1, c1, r2, c2);
}
return 0;
case 'q':
if (r1 == r2 || c1 == c2 || rDiff == cDiff) {
return isPathClear(r1, c1, r2, c2);
}
return 0;
case 'k':
if (rDiff <= 1 && cDiff <= 1) {
return 1;
}
return 0;
}
return 0;
}
int main() {
int r1, c1, r2, c2;
int isWhiteTurn = 1;
printf("Welcome to Simple C Chess!\n");
printf("UPPERCASE = White | lowercase = Black\n");
printf("Enter moves as 4 numbers: startRow startCol endRow endCol (e.g., 6 4 4 4)\n");
while (1) {
printBoard();
if (isWhiteTurn) {
printf("White's Turn (UPPERCASE): ");
} else {
printf("Black's Turn (lowercase): ");
}
if (scanf("%d %d %d %d", &r1, &c1, &r2, &c2) != 4) {
printf("Invalid input! Please enter 4 numbers.\n");
while (getchar() != '\n');
continue;
}
if (isValidMove(r1, c1, r2, c2, isWhiteTurn)) {
char capturedPiece = board[r2][c2];
board[r2][c2] = board[r1][c1];
board[r1][c1] = '.';
if (capturedPiece == 'k') {
printBoard();
printf("GAME OVER! White wins by capturing the Black King!\n");
break;
} else if (capturedPiece == 'K') {
printBoard();
printf("GAME OVER! Black wins by capturing the White King!\n");
break;
}
isWhiteTurn = !isWhiteTurn;
} else {
printf("\n>>> Oops! That move is not allowed. Try again! <<<\n");
}
}
return 0;
}
