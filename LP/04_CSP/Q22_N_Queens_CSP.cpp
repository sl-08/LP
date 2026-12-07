#include<iostream>
#include<cmath>
using namespace std;
#define N 8
int board[N];
bool isSafe(int row,int col){
    for(int r=0;r<row;r++){
        int c=board[r];
        if(c==col || abs(c-col)==abs(r-row)) return false;
    }
    return true;
}
bool solve(int row){
    if(row==N) return true;
    for(int col=0;col<N;col++) if(isSafe(row,col)){
        board[row]=col;
        if(solve(row+1)) return true;
        board[row]=-1;
    }
    return false;
}
int main(){
    for(int i=0;i<N;i++) board[i]=-1;
    if(solve(0)){
        cout<<"8 Queens Solution:\n";
        for(int i=0;i<N;i++){
            for(int j=0;j<N;j++) cout<<(board[i]==j?"Q ":". ");
            cout<<endl;
        }
    }else cout<<"No solution";
    return 0;
}
