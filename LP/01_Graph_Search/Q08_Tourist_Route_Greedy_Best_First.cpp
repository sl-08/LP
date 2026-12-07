#include<iostream>
using namespace std;
#define N 6

int graph[N][N]={
    {0,1,1,0,0,0},
    {1,0,0,1,1,0},
    {1,0,0,0,1,0},
    {0,1,0,0,0,1},
    {0,1,1,0,0,1},
    {0,0,0,1,1,0}
};
int h[N]={8,6,5,3,2,0};
int visited[N]={0},parent[N];

void greedy(int start,int goal){
    int open[20],count=0;
    for(int i=0;i<N;i++) parent[i]=-1;
    open[count++]=start; visited[start]=1;

    while(count>0){
        int best=0;
        for(int i=1;i<count;i++) if(h[open[i]]<h[open[best]]) best=i;
        int cur=open[best];
        count--; open[best]=open[count];
        cout<<"Selected "<<char('A'+cur)<<" h="<<h[cur]<<endl;
        if(cur==goal) break;

        for(int i=0;i<N;i++) if(graph[cur][i] && !visited[i]){
            visited[i]=1; parent[i]=cur; open[count++]=i;
        }
    }
    if(!visited[goal]) { cout<<"No path found"; return; }
    int path[N],n=0;
    for(int v=goal;v!=-1;v=parent[v]) path[n++]=v;
    cout<<"Path: ";
    for(int i=n-1;i>=0;i--) cout<<char('A'+path[i])<<" ";
    cout<<endl;
}

int main(){
    cout<<"Tourist Route using Greedy Best First Search\n";
    greedy(0,5);
    return 0;
}
