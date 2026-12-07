#include<iostream>
using namespace std;
#define N 6
#define INF 9999

int graph[N][N]={
    {0,2,4,0,0,0},
    {2,0,1,5,0,0},
    {4,1,0,3,6,0},
    {0,5,3,0,2,4},
    {0,0,6,2,0,2},
    {0,0,0,4,2,0}
};

int h[N]={7,6,4,2,1,0};
int g[N],f[N],parent[N],openList[20],closedList[20];
int openCount=0,closedCount=0;

void printPath(int goal){
    int path[N],count=0;
    while(goal!=-1) { path[count++]=goal; goal=parent[goal]; }
    cout<<"Path: ";
    for(int i=count-1;i>=0;i--) cout<<char('A'+path[i])<<" ";
    cout<<endl;
}

void display(){
    cout<<"OPEN: ";
    for(int i=0;i<openCount;i++) cout<<char('A'+openList[i])<<"("<<f[openList[i]]<<") ";
    cout<<" CLOSED: ";
    for(int i=0;i<closedCount;i++) cout<<char('A'+closedList[i])<<" ";
    cout<<endl;
}

void AStar(int start,int goal){
    for(int i=0;i<N;i++) { g[i]=f[i]=INF; parent[i]=-1; }
    openCount=closedCount=0;
    g[start]=0; f[start]=h[start]; openList[openCount++]=start;

    while(openCount>0){
        int best=0;
        for(int i=1;i<openCount;i++)
            if(f[openList[i]]<f[openList[best]]) best=i;

        int cur=openList[best];
        openCount--;
        openList[best]=openList[openCount];
        closedList[closedCount++]=cur;

        cout<<"Selected: "<<char('A'+cur)<<endl;
        display();

        if(cur==goal) { printPath(goal); cout<<"Total cost: "<<g[goal]<<endl; return; }

        for(int i=0;i<N;i++){
            if(graph[cur][i]>0){
                int newG=g[cur]+graph[cur][i];
                if(newG<g[i]){
                    g[i]=newG; f[i]=newG+h[i]; parent[i]=cur;
                    bool found=false;
                    for(int j=0;j<openCount;j++) if(openList[j]==i) found=true;
                    if(!found) openList[openCount++]=i;
                }
            }
        }
    }
    cout<<"No path found"<<endl;
}

int main(){
    cout<<"Emergency Ambulance Dispatch using A* Search\n";
    AStar(0,5);
    return 0;
}
