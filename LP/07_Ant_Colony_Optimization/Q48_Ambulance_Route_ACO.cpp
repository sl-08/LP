
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 6
#define ANT 4
#define ITER 50

double cost[N][N]={
    {0,4,2,0,0,0},
    {4,0,1,5,0,0},
    {2,1,0,8,10,0},
    {0,5,8,0,2,6},
    {0,0,10,2,0,3},
    {0,0,0,6,3,0}
};

double pheromone[N][N];

double alpha=1,beta=2,rho=0.5,Q=1;

// Initialize pheromone
void initialize(){
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            pheromone[i][j]=1;
        }
    }
}

// Select next location
int selectNext(int current,bool visited[]){
    int next=-1;
    double best=-1;

    for(int i=0;i<N;i++){
        if(!visited[i] && cost[current][i]>0){

            double heuristic=1.0/cost[current][i];

            double score=pow(pheromone[current][i],alpha)
                        *pow(heuristic,beta);

            if(score>best){
                best=score;
                next=i;
            }
        }
    }

    return next;
}

// Construct ambulance route
void constructRoute(int route[],double &time){
    bool visited[N]={false};

    int current=0;
    route[0]=0;
    visited[0]=true;
    time=0;

    int k=1;

    while(current!=N-1){

        int next=selectNext(current,visited);

        if(next==-1){
            time=999999;
            return;
        }

        route[k++]=next;
        visited[next]=true;

        time+=cost[current][next];
        current=next;
    }
}

// Pheromone evaporation
void evaporate(){
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            pheromone[i][j]*=(1-rho);
        }
    }
}

// Pheromone deposition
void deposit(int route[],double time){
    if(time>=999999) return;

    for(int i=0;i<N-1;i++){
        int a=route[i];
        int b=route[i+1];

        pheromone[a][b]+=Q/time;
        pheromone[b][a]+=Q/time;
    }
}

int main(){
    srand(1);

    initialize();

    int bestRoute[N];
    double bestTime=999999;

    cout<<"Ambulance Route Optimization using ACO\n";

    for(int it=0;it<ITER;it++){

        int routes[ANT][N];
        double times[ANT];

        for(int a=0;a<ANT;a++){

            constructRoute(routes[a],times[a]);

            if(times[a]<bestTime){
                bestTime=times[a];

                for(int j=0;j<N;j++)
                    bestRoute[j]=routes[a][j];
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++){
            deposit(routes[a],times[a]);
        }

        cout<<"Iteration "<<it+1
            <<" Best Time: "<<bestTime<<endl;
    }

    cout<<"\nBest Ambulance Route:\n";

    for(int i=0;i<N;i++){
        cout<<bestRoute[i]<<" -> ";
        if(bestRoute[i]==N-1) break;
    }

    cout<<"END";

    cout<<"\nMinimum Travelling Time: "
        <<bestTime<<endl;

    return 0;
}
