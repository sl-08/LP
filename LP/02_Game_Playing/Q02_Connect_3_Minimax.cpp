#include<iostream>
using namespace std;
#define N 4
#define DEPTH 4

void display(char b[N][N]){
    for(int i=0;i<N;i++){ for(int j=0;j<N;j++) cout<<b[i][j]<<" "; cout<<endl; }
}
void makeMove(char b[N][N],int col,char p){
    for(int r=N-1;r>=0;r--) if(b[r][col]=='-'){ b[r][col]=p; break; }
}
void undoMove(char b[N][N],int col){
    for(int r=0;r<N;r++) if(b[r][col]!='-'){ b[r][col]='-'; break; }
}
char winner(char b[N][N]){
    for(int i=0;i<N;i++) for(int j=0;j<2;j++)
        if(b[i][j]!='-' && b[i][j]==b[i][j+1] && b[i][j]==b[i][j+2]) return b[i][j];
    for(int i=0;i<2;i++) for(int j=0;j<N;j++)
        if(b[i][j]!='-' && b[i][j]==b[i+1][j] && b[i][j]==b[i+2][j]) return b[i][j];
    for(int i=0;i<2;i++) for(int j=0;j<2;j++){
        if(b[i][j]!='-' && b[i][j]==b[i+1][j+1] && b[i][j]==b[i+2][j+2]) return b[i][j];
        if(b[i][j+2]!='-' && b[i][j+2]==b[i+1][j+1] && b[i][j+2]==b[i+2][j]) return b[i][j+2];
    }
    return '-';
}
bool full(char b[N][N]){ for(int j=0;j<N;j++) if(b[0][j]=='-') return false; return true; }

int minimax(char b[N][N],int depth,bool maxTurn){
    char w=winner(b);
    if(w=='X') return 10;
    if(w=='O') return -10;
    if(full(b) || depth==DEPTH) return 0;
    if(maxTurn){
        int best=-1000;
        for(int c=0;c<N;c++) if(b[0][c]=='-'){
            makeMove(b,c,'X'); int score=minimax(b,depth+1,false); undoMove(b,c);
            if(score>best) best=score;
        }
        return best;
    }else{
        int best=1000;
        for(int c=0;c<N;c++) if(b[0][c]=='-'){
            makeMove(b,c,'O'); int score=minimax(b,depth+1,true); undoMove(b,c);
            if(score<best) best=score;
        }
        return best;
    }
}
int bestMove(char b[N][N]){
    int best=-1000,move=-1;
    for(int c=0;c<N;c++) if(b[0][c]=='-'){
        makeMove(b,c,'X'); int score=minimax(b,1,false); undoMove(b,c);
        if(score>best){ best=score; move=c; }
    }
    return move;
}
int main(){
    char board[N][N]={{'-','-','-','-'},{'-','-','-','-'},{'-','-','-','-'},{'-','-','-','-'}};
    cout<<"Connect-3 Minimax (X = AI, O = Human)\n";
    while(true){
        int move=bestMove(board);
        if(move==-1){ cout<<"Game Draw"; break; }
        makeMove(board,move,'X'); display(board);
        if(winner(board)=='X'){ cout<<"AI Wins"; break; }
        if(full(board)){ cout<<"Game Draw"; break; }
        int col;
        cout<<"Enter column (0-3): "; cin>>col;
        if(col<0 || col>=N || board[0][col]!='-'){ cout<<"Invalid column. Try again.\n"; continue; }
        makeMove(board,col,'O');
        if(winner(board)=='O'){ display(board); cout<<"You Win"; break; }
        if(full(board)){ display(board); cout<<"Game Draw"; break; }
    }
    return 0;
}
