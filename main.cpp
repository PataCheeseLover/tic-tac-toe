#include <iostream>
#include <vector>
using namespace std;

class Board{
    public:
        vector<vector<char>> create_board(int rows, int columns){
            return vector<vector<char>>(rows, vector<char>(columns, ' '));
        }
};

class Player{
    public:
        char mark;
        Player(char m) : mark(m) {}
        int place_mark(vector<vector<char>>& board,int x, int y){
                if(x > 0 && x <= board.size() && y > 0 && y <= board[0].size() && board[x-1][y-1] == ' '){
                    board[x - 1][y - 1] = mark;
                    return 0;
                }
                else {
                    cout << "\nInvalid position.\n";
                    return 1;
                }
        }
};

int check_diag_lr(vector<vector<char>>& board, int cols, int rows, int num){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            if(board[i][j] != ' ' && rows - i - num >= 0 && cols - j - num >= 0){
                int consecutive = 1;
                for (int k = 1; k<num; k++){
                    if(board[i+k][j+k] == board[i][j]){
                        consecutive++;
                    }
                }
                if(consecutive >= num){    
                    cout << board[i][j] << " wins!\n";
                    return 0;
                }
            }  
        }
    }
    return 1;
}

int check_diag_rl(vector<vector<char>>& board, int cols, int rows, int num){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            if(board[i][j] != ' ' && i + num <= rows && j - num + 1 >= 0){
                int consecutive = 1;
                for (int k = 1; k<num; k++){
                    if(board[i+k][j-k] == board[i][j]) consecutive++;
                }
                if(consecutive >= num){    
                    cout << board[i][j] << " wins!\n";
                    return 0;
                }
            }
        }
    }
    return 1;
}

int check_row(vector<vector<char>>& board, int cols, int rows, int num){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            if(board[i][j] != ' ' && j + num <= cols){
               int consecutive = 1;
                for(int k = 1; k < num; k++){
                    if(board[i][j+k] == board[i][j]) consecutive++;
                }
                if (consecutive >= num){
                    cout << board[i][j] << " wins!\n";
                    return 0;
                }
            }
        }
    }
    return 1;
}

int check_col(vector<vector<char>>& board, int cols, int rows, int num){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            if(board[i][j] != ' ' && i + num <= rows){
                int consecutive = 1;
                for(int k = 1; k < num; k++){
                    if(board[i+k][j] == board[i][j]) consecutive++;
                }
                if (consecutive >= num){
                    cout << board[i][j] << " wins!\n";
                    return 0;
                }
            }
        }
    }
    return 1;
}

int check_tie(vector<vector<char>>& board){
    int count = 0;
    for(auto& row : board){
        for(auto& cell : row){
            if(cell == ' ')
                count++;
            
        }
    if (count == 0){
        cout << "It's a tie!\n";
        return 0;
    }
    else return 1;
    }
    return 1;
}

int check(vector<vector<char>>& board, int cols, int rows, int num){
    if(check_diag_lr(board, cols, rows, num) == 0 || check_diag_rl(board, cols, rows, num) == 0 ||
        check_row(board, cols, rows, num) == 0 || check_col(board, cols, rows, num) == 0 || check_tie(board) == 0) return 0;

    return 1;
}

int play(vector<vector<char>>& board, Player& player, int nrows, int ncols, int nwin){
    int x, y, result;
    while (true){
        cout << player.mark << " is playing\n";
        cout << "Type in your move\n";
        cout << "row: ";
        cin >> x;
        cout << "\ncolumn: ";
        cin >> y;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if(player.place_mark(board, x, y) == 0) break;
    }
    return check(board, ncols, nrows, nwin);
}

int main(){

    Board game;

    int nrows, ncols, nwin;

    cout << "Insert the number of rows: ";
    cin >> nrows;
    cout << "\nInsert the number of columns: ";
    cin >> ncols;
    cout << "\nInsert the length of winning chain: ";
    cin >> nwin;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<vector<char>> board = game.create_board(nrows, ncols);

    Player X('X');
    Player O('O');

    int active = -1;
    int t = 1;
    while(t == 1){

        for(auto& row: board){
            cout << '|';
            for(auto& cell : row){
                cout << cell << '|';
            }
            cout << "\n";
        }
        if (active == -1) t = play(board, X, nrows, ncols, nwin);
        else t = play(board, O, nrows, ncols, nwin);

        active *= -1;


    }

    return 0;
}