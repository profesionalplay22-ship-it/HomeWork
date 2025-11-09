#include <iostream>

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

char currentMarker;
int currentPlayer;

void drawBoard() {
    std::cout << "\n";
    for (int i = 0; i < 3; i++) {
        std::cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << " \n";
        if (i < 2) std::cout << "---|---|---\n";
    }
    std::cout << "\n";
}

bool placeMarker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;
    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = currentMarker;
        return true;
    }
    else {
        return false;
    }
}

int checkWinner() {
    for (int i = 0; i < 3; i++)
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return currentPlayer;

    for (int i = 0; i < 3; i++)
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return currentPlayer;

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return currentPlayer;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return currentPlayer;

    return 0;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 1) ? 2 : 1;
    currentMarker = (currentMarker == 'X') ? 'O' : 'X';
}

int main() {
    std::cout << "Tic-Tac-Toe (2 Players)\n";
    std::cout << "Player 1, choose X or O: ";
    char markerP1;
    std::cin >> markerP1;
    currentPlayer = 1;
    currentMarker = markerP1;

    drawBoard();

    int winner = 0;
    for (int i = 0; i < 9; i++) {
        std::cout << "Player " << currentPlayer << ", choose your position (1-9): ";
        int slot;
        std::cin >> slot;

        if (slot < 1 || slot > 9 || !placeMarker(slot)) {
            std::cout << "Invalid move, try again.\n";
            i--;
            continue;
        }

        drawBoard();
        winner = checkWinner();
        if (winner == 1 || winner == 2) {
            std::cout << "Player " << winner << " wins!\n";
            break;
        }
        switchPlayer();
    }

    if (winner == 0)
        std::cout << "It's a draw!\n";
}
