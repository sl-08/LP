#include<iostream>
using namespace std;
#define N 7
#define C 4
int adj[N][N]={
 {0,1,1,0,0,0,0},{1,0,1,1,0,0,0},{1,1,0,1,1,0,0},
 {0,1,1,0,1,1,0},{0,0,1,1,0,1,1},{0,0,0,1,1,0,1},{0,0,0,0,1,1,0}
};
int color[N];
string colors[C]={"Red","Green","Blue","Yellow"};
bool isSafe(int node,int c){
    for(int i=0;i<N;i++) if(adj[node][i] && color[i]==c) return false;
    return true;
}
bool solve(int node){
    if(node==N) return true;
    for(int c=0;c<C;c++) if(isSafe(node,c)){
        color[node]=c;
        if(solve(node+1)) return true;
        color[node]=-1;
    }
    return false;
}
int main(){
    for(int i=0;i<N;i++) color[i]=-1;
    if(solve(0)){
        cout<<"Map Coloring Solution:\n";
        for(int i=0;i<N;i++) cout<<"State "<<char('A'+i)<<" : "<<colors[color[i]]<<endl;
    }else cout<<"No solution";
    return 0;
}
