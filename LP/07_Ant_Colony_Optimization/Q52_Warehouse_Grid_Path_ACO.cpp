
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define N 6
#define ANT 4
#define ITER 50

// 0 = Free cell, 1 = Obstacle
int grid[N][N]={
    {0,0,0,1,0,0},
    {1,0,0,1,0,0},
    {0,0,1,0,0,0},
    {0,0,1,0,1,0},
    {0,0,0,0,0,0},
    {1,1,0,1,0,0}
};

double pheromone[N][N][4];

int dx[4]={-1,1,0,0};
int dy[4]={0,0,-1,1};

int startX=0,startY=0;
int endX=5,endY=5;

void initialize(){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            for(int k=0;k<4;k++)
                pheromone[i][j][k]=1;
}

int heuristic(int x,int y){
    return abs(endX-x)+abs(endY-y);
}

bool valid(int x,int y){
    return x>=0 && x<N && y>=0 && y<N && grid[x][y]==0;
}

bool findPath(int pathX[],int pathY[],int &length){
    bool visited[N][N]={false};

    int x=startX,y=startY;
    length=0;

    pathX[length]=x;
    pathY[length]=y;
    length++;

    visited[x][y]=true;

    for(int step=0;step<N*N;step++){

        if(x==endX && y==endY)
            return true;

        int next=-1;
        double best=-1;

        for(int k=0;k<4;k++){
            int nx=x+dx[k];
            int ny=y+dy[k];

            if(valid(nx,ny) && !visited[nx][ny]){
                double score=pheromone[x][y][k]/
                             (1+heuristic(nx,ny));

                if(score>best){
                    best=score;
                    next=k;
                }
            }
        }

        if(next==-1)
            return false;

        x+=dx[next];
        y+=dy[next];

        visited[x][y]=true;

        pathX[length]=x;
        pathY[length]=y;
        length++;
    }

    return false;
}

int main(){
    initialize();

    int bestX[N*N],bestY[N*N];
    int bestLength=0;

    cout<<"Warehouse Robot Pathfinding using ACO\n";

    for(int it=0;it<ITER;it++){

        int pathX[N*N],pathY[N*N];
        int length;

        for(int a=0;a<ANT;a++){

            if(findPath(pathX,pathY,length)){

                if(bestLength==0 || length<bestLength){
                    bestLength=length;

                    for(int i=0;i<length;i++){
                        bestX[i]=pathX[i];
                        bestY[i]=pathY[i];
                    }
                }
            }
        }

        // Pheromone evaporation
        for(int i=0;i<N;i++)
            for(int j=0;j<N;j++)
                for(int k=0;k<4;k++)
                    pheromone[i][j][k]*=0.5;

        // Pheromone update
        if(bestLength>0){
            for(int i=0;i<bestLength-1;i++){
                int x=bestX[i];
                int y=bestY[i];
                int nx=bestX[i+1];
                int ny=bestY[i+1];

                for(int k=0;k<4;k++){
                    if(x+dx[k]==nx && y+dy[k]==ny)
                        pheromone[x][y][k]+=1.0/bestLength;
                }
            }
        }
    }

    if(bestLength==0){
        cout<<"No valid path found!";
        return 0;
    }

    cout<<"\nOptimized Robot Path:\n";

    for(int i=0;i<bestLength;i++)
        cout<<"("<<bestX[i]<<","<<bestY[i]<<") -> ";

    cout<<"END";

    cout<<"\nTotal Path Steps: "<<bestLength-1<<endl;

    // Display grid with optimized path
    cout<<"\nWarehouse Grid:\n";

    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){

            bool onPath=false;

            for(int k=0;k<bestLength;k++)
                if(bestX[k]==i && bestY[k]==j)
                    onPath=true;

            if(i==startX && j==startY)
                cout<<"S ";
            else if(i==endX && j==endY)
                cout<<"D ";
            else if(grid[i][j]==1)
                cout<<"# ";
            else if(onPath)
                cout<<"* ";
            else
                cout<<". ";
        }
        cout<<endl;
    }

    return 0;
}