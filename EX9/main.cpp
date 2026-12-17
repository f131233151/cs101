#include <iostream>
#include <limits>
using namespace std;

class TicTacToe {
private:
    static const int SIZE = 3;

    char board[SIZE][SIZE];
    char currentPlayer;

    // 初始化棋盤
    void initializeBoard() {
        char number = '1';

        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                board[i][j] = number++;
            }
        }
    }

    // 取得目前玩家編號 (X 為 Player 1，O 為 Player 2)
    int playerNumber() const {
        return (currentPlayer == 'X') ? 1 : 2;
    }

    // 顯示遊戲畫面
    void displayBoard() const {
        cout << "\n-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X)  -  Player 2 (O)\n\n";

        for (int i = 0; i < SIZE; i++) {
            cout << " ";

            for (int j = 0; j < SIZE; j++) {
                cout << board[i][j];

                if (j < SIZE - 1) {
                    cout << " | ";
                }
            }

            cout << endl;

            if (i < SIZE - 1) {
                cout << "-----------\n";
            }
        }

        cout << endl;
    }

    // 檢查輸入位置是否合法
    bool isValidMove(int position) const {
        if (position < 1 || position > SIZE * SIZE) {
            return false;
        }

        int row = (position - 1) / SIZE;
        int col = (position - 1) % SIZE;

        if (board[row][col] == 'X' ||
            board[row][col] == 'O') {
            return false;
        }

        return true;
    }

    // 放置棋子
    void makeMove(int position) {
        int row = (position - 1) / SIZE;
        int col = (position - 1) % SIZE;

        board[row][col] = currentPlayer;
    }

    // 判斷目前玩家是否獲勝
    bool checkWinner() const {

        // 檢查橫排與直排
        for (int i = 0; i < SIZE; i++) {
            bool rowWin = true;
            bool colWin = true;

            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] != currentPlayer) {
                    rowWin = false;
                }

                if (board[j][i] != currentPlayer) {
                    colWin = false;
                }
            }

            if (rowWin || colWin) {
                return true;
            }
        }

        // 檢查兩條對角線
        bool diagonalWin = true;
        bool antiDiagonalWin = true;

        for (int i = 0; i < SIZE; i++) {
            if (board[i][i] != currentPlayer) {
                diagonalWin = false;
            }

            if (board[i][SIZE - 1 - i] != currentPlayer) {
                antiDiagonalWin = false;
            }
        }

        return diagonalWin || antiDiagonalWin;
    }

    // 判斷棋盤是否已滿
    bool isDraw() const {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] != 'X' &&
                    board[i][j] != 'O') {
                    return false;
                }
            }
        }

        return true;
    }

    // 切換玩家
    void switchPlayer() {
        if (currentPlayer == 'X') {
            currentPlayer = 'O';
        }
        else {
            currentPlayer = 'X';
        }
    }

public:
    // 建構子：初始化棋盤
    TicTacToe() {
        currentPlayer = 'X';
        initializeBoard();
    }

    // 執行遊戲
    void play() {
        int position;

        while (true) {

            displayBoard();

            cout << "Player " << playerNumber()
                 << ", 請輸入『1~9』的數字: ";

            // 檢查是否為有效數字輸入
            if (!(cin >> position)) {

                // 輸入結束 (EOF)，離開遊戲避免無窮迴圈
                if (cin.eof()) {
                    cout << endl;
                    return;
                }

                cout << "請重新輸入下一步\n";

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                continue;
            }

            // 清除該行剩下的字元，避免影響下一次輸入
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // 檢查位置是否合法
            if (!isValidMove(position)) {
                cout << "請重新輸入下一步\n";
                continue;
            }

            // 放置棋子
            makeMove(position);

            // 判斷是否獲勝
            if (checkWinner()) {
                displayBoard();
                cout << "==>Player " << playerNumber() << " win\n";
                break;
            }

            // 判斷是否平手
            if (isDraw()) {
                displayBoard();
                cout << "==>Game draw\n";
                break;
            }

            // 換下一位玩家
            switchPlayer();
        }
    }
};

// 主程式
int main() {
    TicTacToe game;

    game.play();

    return 0;
}MA
