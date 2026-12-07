
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 7
#define ANT 4
#define ITER 50

double cost[N][N];
double pheromone[N][N];

double alpha=1,beta=2,rho=0.5,Q=1;

// Initialize cost and pheromone
void initialize(){
    double c[N][N]={
        {0,4,3,7,0,0,0},
        {4,0,2,5,6,0,0},
        {3,2,0,0,4,7,0},
        {7,5,0,0,3,4,6},
        {0,6,4,3,0,2,5},
        {0,0,7,4,2,0,3},
        {0,0,0,6,5,3,0}
    };

    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            cost[i][j]=c[i][j];
            pheromone[i][j]=1;
        }
}

// Select the next connected location
int selectNext(int current,bool visited[]){
    int next=-1;
    double best=-1;

    for(int i=0;i<N;i++){
        if(!visited[i] && cost[current][i]>0){
            double heuristic=1.0/cost[current][i];
            double score=pheromone[current][i]*heuristic;

            if(score>best){
                best=score;
                next=i;
            }
        }
    }
    return next;
}

// Construct a connected network
void constructTour(int tour[],int parent[],double &length){
    bool visited[N]={false};

    tour[0]=0;
    visited[0]=true;
    length=0;

    for(int k=1;k<N;k++){
        int next=-1,from=-1;
        double best=-1;

        // Check all visited locations
        for(int j=0;j<N;j++){
            if(visited[j]){
                int x=selectNext(j,visited);

                if(x!=-1){
                    double score=pheromone[j][x]/cost[j][x];

                    if(score>best){
                        best=score;
                        next=x;
                        from=j;
                    }
                }
            }
        }

        if(next==-1) return;

        tour[k]=next;
        parent[next]=from;
        visited[next]=true;
        length+=cost[from][next];
    }
}

// Pheromone evaporation
void evaporate(){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            pheromone[i][j]*=(1-rho);
}

// Pheromone deposition
void deposit(int parent[],double length){
    if(length==0) return;

    for(int i=1;i<N;i++){
        int a=parent[i];
        int b=i;

        pheromone[a][b]+=Q/length;
        pheromone[b][a]+=Q/length;
    }
}

int main(){
    srand(1);
    initialize();

    int bestTour[N],bestParent[N];
    double bestCost=999999;

    cout<<"Water Pipeline Network using ACO\n";

    for(int it=0;it<ITER;it++){
        int tours[ANT][N];
        int parents[ANT][N];
        double lengths[ANT];

        for(int a=0;a<ANT;a++){
            constructTour(tours[a],parents[a],lengths[a]);

            if(lengths[a]<bestCost){
                bestCost=lengths[a];

                for(int j=0;j<N;j++){
                    bestTour[j]=tours[a][j];
                    bestParent[j]=parents[a][j];
                }
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++)
            deposit(parents[a],lengths[a]);
    }

    cout<<"\nOptimized Pipeline Connections:\n";

    for(int i=1;i<N;i++)
        cout<<bestParent[i]<<" -> "<<i
            <<"  Cost: "<<cost[bestParent[i]][i]<<endl;

    cout<<"\nTotal Installation Cost: "<<bestCost<<endl;

    return 0;
}