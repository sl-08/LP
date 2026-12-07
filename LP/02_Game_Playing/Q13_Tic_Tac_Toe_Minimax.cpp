#include<iostream>
using namespace std;
#define N 3
void display(char b[N][N]){
    for(int i=0;i<N;i++){ for(int j=0;j<N;j++) cout<<b[i][j]<<" "; cout<<endl; }
}
char winner(char b[N][N]){
    for(int i=0;i<N;i++){
        if(b[i][0]!='-' && b[i][0]==b[i][1] && b[i][1]==b[i][2]) return b[i][0];
        if(b[0][i]!='-' && b[0][i]==b[1][i] && b[1][i]==b[2][i]) return b[0][i];
    }
    if(b[0][0]!='-' && b[0][0]==b[1][1] && b[1][1]==b[2][2]) return b[0][0];
    if(b[0][2]!='-' && b[0][2]==b[1][1] && b[1][1]==b[2][0]) return b[0][2];
    return '-';
}
bool full(char b[N][N]){
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(b[i][j]=='-') return false;
    return true;
}
int minimax(char b[N][N],bool maxTurn){
    char w=winner(b);
    if(w=='X') return 10;
    if(w=='O') return -10;
    if(full(b)) return 0;
    if(maxTurn){
        int best=-1000;
        for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(b[i][j]=='-'){
            b[i][j]='X'; int score=minimax(b,false); b[i][j]='-';
            if(score>best) best=score;
        }
        return best;
    }else{
        int best=1000;
        for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(b[i][j]=='-'){
            b[i][j]='O'; int score=minimax(b,true); b[i][j]='-';
            if(score<best) best=score;
        }
        return best;
    }
}
int bestMove(char b[N][N]){
    int best=-1000,move=-1;
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(b[i][j]=='-'){
        b[i][j]='X'; int score=minimax(b,false); b[i][j]='-';
        if(score>best){ best=score; move=i*N+j; }
    }
    return move;
}
int main(){
    char b[N][N]={{'-','-','-'},{'-','-','-'},{'-','-','-'}};
    cout<<"Tic-Tac-Toe Minimax (X = AI, O = Human)\n";
    while(true){
        int m=bestMove(b); if(m==-1) break;
        b[m/N][m%N]='X'; display(b);
        if(winner(b)=='X'){ cout<<"AI Wins"; break; }
        if(full(b)){ cout<<"Draw"; break; }
        int r,c; cout<<"Enter row and column (1-3): "; cin>>r>>c; r--; c--;
        if(r<0||r>=N||c<0||c>=N||b[r][c]!='-'){ cout<<"Invalid move\n"; continue; }
        b[r][c]='O';
        if(winner(b)=='O'){ display(b); cout<<"You Win"; break; }
        if(full(b)){ display(b); cout<<"Draw"; break; }
    }
    return 0;
}
