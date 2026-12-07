
#include<iostream>
#include<cstdlib>
#include<ctime>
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

double rho=0.5,Q=1;

// Initialize pheromone
void initialize(){
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            for(int k=0;k<4;k++){
                pheromone[i][j][k]=1;
            }
        }
    }
}

// Calculate heuristic distance
int heuristic(int x,int y){
    return abs(endX-x)+abs(endY-y);
}

// Check valid cell
bool valid(int x,int y){
    return x>=0 && x<N &&
           y>=0 && y<N &&
           grid[x][y]==0;
}

// Select next direction
int selectNext(int x,int y,bool visited[N][N]){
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

    return next;
}

// Construct robot path
bool constructPath(int pathX[],int pathY[],int &length){
    bool visited[N][N]={false};

    int x=startX;
    int y=startY;

    length=0;

    pathX[length]=x;
    pathY[length]=y;
    length++;

    visited[x][y]=true;

    for(int step=0;step<N*N;step++){

        if(x==endX && y==endY)
            return true;

        int next=selectNext(x,y,visited);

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

// Pheromone evaporation
void evaporate(){
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            for(int k=0;k<4;k++){
                pheromone[i][j][k]*=(1-rho);
            }
        }
    }
}

// Pheromone deposition
void deposit(int pathX[],int pathY[],int length){

    if(length<=1) return;

    for(int i=0;i<length-1;i++){

        int x=pathX[i];
        int y=pathY[i];

        int nx=pathX[i+1];
        int ny=pathY[i+1];

        for(int k=0;k<4;k++){

            if(x+dx[k]==nx && y+dy[k]==ny){

                pheromone[x][y][k]+=Q/(length-1);
            }
        }
    }
}

// Display warehouse grid
void displayGrid(int bestX[],int bestY[],int bestLength){

    cout<<"\nWarehouse Grid:\n";

    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){

            bool onPath=false;

            for(int k=0;k<bestLength;k++){
                if(bestX[k]==i && bestY[k]==j)
                    onPath=true;
            }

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
}

int main(){

    srand(1);
    initialize();

    int bestX[N*N],bestY[N*N];
    int bestLength=0;

    cout<<"Warehouse Robot Pathfinding using ACO\n";

    // ACO iterations
    for(int it=0;it<ITER;it++){

        int pathsX[ANT][N*N];
        int pathsY[ANT][N*N];
        int lengths[ANT];

        for(int a=0;a<ANT;a++){

            if(constructPath(pathsX[a],pathsY[a],lengths[a])){

                if(bestLength==0 || lengths[a]<bestLength){

                    bestLength=lengths[a];

                    for(int j=0;j<bestLength;j++){
                        bestX[j]=pathsX[a][j];
                        bestY[j]=pathsY[a][j];
                    }
                }
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++){

            if(lengths[a]>0){
                deposit(pathsX[a],pathsY[a],lengths[a]);
            }
        }

        cout<<"Iteration "<<it+1
            <<" Best Steps: "<<bestLength-1<<endl;
    }

    if(bestLength==0){
        cout<<"No valid path found!";
        return 0;
    }

    cout<<"\nOptimized Robot Path:\n";

    for(int i=0;i<bestLength;i++){
        cout<<"("<<bestX[i]<<","<<bestY[i]<<")";

        if(i<bestLength-1)
            cout<<" -> ";
    }

    cout<<"\nTotal Path Steps: "<<bestLength-1<<endl;

    displayGrid(bestX,bestY,bestLength);

    return 0;
}
