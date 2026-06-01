#include <array>
#include <iostream>
#include <string>

using Board = std::array<std::array<char, 3>, 3>;

void printBoard(const Board& board)
{

    for (const auto& row: board) {
        for (const auto& cell : row) {
            std::cout << cell << "|";
        }
        std::cout << '\n';
    }
}

void getMove(const char& player, int& row_pos, int& col_pos) {
    std::cout << "Pick a position to play: " << player << '\n';

    std::cout << "col: ";
    std::cin >> col_pos;
    col_pos--;

    std::cout << "row: ";
    std::cin >> row_pos;
    row_pos--;
}

bool checkMove(const Board& board, int row_pos, int col_pos) {
    if (row_pos < 0 || row_pos > 2) {
        return false;
    }
    if (col_pos <0 || col_pos > 2) {
        return false;
    }

    return board[row_pos][col_pos] == '?';

}

void changePlayer(char& player) {
    player = (player == 'x') ? 'o' : 'x';
}

bool checkWin(const Board& board, char player)
{
    // Rows
    for (int row = 0; row < 3; row++)
    {
        if (board[row][0] == player &&
            board[row][1] == player &&
            board[row][2] == player)
        {
            return true;
        }
    }

    // Columns
    for (int col = 0; col < 3; col++)
    {
        if (board[0][col] == player &&
            board[1][col] == player &&
            board[2][col] == player)
        {
            return true;
        }
    }

    // Main diagonal
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
    {
        return true;
    }

    // Other diagonal
    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
    {
        return true;
    }

    return false;
}

int main(){
    Board board = {
        {
            {'?', '?', '?'},
            {'?', '?', '?'},
            {'?', '?', '?'}
        }
    };

    char player = 'x';
    int row_pos = 0;
    int col_pos = 0;

    bool game_won = false;

    while (!game_won) {

        printBoard(board);
        std::cout << "\n";
        getMove(player, row_pos, col_pos);

        if (checkMove(board, row_pos, col_pos)) {
            board[row_pos][col_pos] = player;
        }
        else {
            std::cout << "Invalid Move \n";
        }

        if (checkWin(board, player)) {
            std::cout << player << " Wins!" << "\n";
            printBoard(board);
            game_won = true;
        }
        else {
            changePlayer(player);
        }
    }

    return 0;
}