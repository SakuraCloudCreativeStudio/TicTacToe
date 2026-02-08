#include <iostream>
using namespace std;

char board[3][3];

// 初始化棋盤
void initBoard() {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            board[i][j] = ' ';
}

// 顯示棋盤
void drawBoard() {
    cout << "\n";
    for (int i = 0; i < 3; ++i) {
        cout << " ";
        for (int j = 0; j < 3; ++j) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

// 判斷是否合法落子
bool isValidMove(int r, int c) {
    return r >= 0 && r < 3 && c >= 0 && c < 3 && board[r][c] == ' ';
}

// 勝利判定
bool checkWin(char player) {
    // 行 & 列
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;
    }
    // 對角線
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;

    return false;
}

// 平局判定
bool checkDraw() {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ')
                return false;
    return true;
}

int main() {
    initBoard();
    char currentPlayer = 'X';

    while (true) {
        drawBoard();
        int row, col;

        cout << "Player " << currentPlayer << " enter row and column (1-3 1-3): ";
        if (!(cin >> row >> col)) {
            if (cin.eof()) break;
            cout << "Invalid input. Please enter numbers.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        row--; col--;

        if (!isValidMove(row, col)) {
            cout << "Invalid move. Try again.\n";
            continue;
        }

        board[row][col] = currentPlayer;

        if (checkWin(currentPlayer)) {
            drawBoard();
            cout << "Player " << currentPlayer << " wins!\n";
            break;
        }

        if (checkDraw()) {
            drawBoard();
            cout << "It's a draw!\n";
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}
