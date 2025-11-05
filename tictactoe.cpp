#include <iostream>
#include <vector>
#include <limits>
using namespace std;

vector<char> board(9, ' ');

const char HUMAN = 'X';
const char AI = 'O';


int winCombos[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

void printBoard() {
    cout << "\n";
    for (int i = 0; i < 9; i++) {
        cout << " " << board[i] << " ";
        if (i % 3 != 2) cout << "|";
        if (i % 3 == 2 && i < 8) cout << "\n---+---+---\n";
    }
    cout << "\n\n";
}

bool isFull() {
    for (char c : board) if (c == ' ') return false;
    return true;
}

char checkWinner() {
    for (auto &combo : winCombos) {
        if (board[combo[0]] != ' ' &&
            board[combo[0]] == board[combo[1]] &&
            board[combo[1]] == board[combo[2]]) {
            return board[combo[0]];
        }
    }
    if (isFull()) return 'T';
    return ' ';
}

int minimax(bool isMaximizing) {
    char winner = checkWinner();
    if (winner == AI) return +10;
    if (winner == HUMAN) return -10;
    if (winner == 'T') return 0;

    if (isMaximizing) {
        int bestScore = numeric_limits<int>::min();
        for (int i = 0; i < 9; i++) {
            if (board[i] == ' ') {
                board[i] = AI;
                int score = minimax(false);
                board[i] = ' ';
                bestScore = max(bestScore, score);
            }
        }
        return bestScore;
    } else { 
        int bestScore = numeric_limits<int>::max();
        for (int i = 0; i < 9; i++) {
            if (board[i] == ' ') {
                board[i] = HUMAN;
                int score = minimax(true);
                board[i] = ' ';
                bestScore = min(bestScore, score);
            }
        }
        return bestScore;
    }
}


void aiMove() {
    int bestScore = numeric_limits<int>::min();
    int bestMove = -1;

    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            board[i] = AI;
            int score = minimax(false);
            board[i] = ' ';
            if (score > bestScore) {
                bestScore = score;
                bestMove = i;
            }
        }
    }
    board[bestMove] = AI;
}

void humanMove() {
    int pos;
    while (true) {
        cout << "Enter your move (1-9): ";
        cin >> pos;
        if (cin.fail() || pos < 1 || pos > 9 || board[pos - 1] != ' ') {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid move! Try again.\n";
        } else {
            break;
        }
    }
    board[pos - 1] = HUMAN;
}

int main() {
    cout << "=== Tic-Tac-Toe (Minimax AI) ===\n";
    printBoard();

    while (true) {
        humanMove();
        printBoard();
        if (checkWinner() != ' ') break;

        aiMove();
        cout << "AI's move:\n";
        printBoard();
        if (checkWinner() != ' ') break;
    }

    char winner = checkWinner();
    if (winner == HUMAN) cout << "You win!\n";
    else if (winner == AI) cout << "AI wins!\n";
    else cout << "It's a tie!\n";

    return 0;
}
