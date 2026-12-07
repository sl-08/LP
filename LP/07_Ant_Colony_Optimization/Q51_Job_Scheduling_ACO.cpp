
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 10
#define ANT 4
#define ITER 50

// Processing time between jobs
double cost[N][N]={
    {0,4,2,5,3,6,4,7,5,3},
    {4,0,3,5,2,4,6,3,5,4},
    {2,3,0,4,5,3,2,6,4,5},
    {5,5,4,0,3,2,5,4,6,3},
    {3,2,5,3,0,4,3,5,2,6},
    {6,4,3,2,4,0,5,3,4,2},
    {4,6,2,5,3,5,0,4,3,5},
    {7,3,6,4,5,3,4,0,2,4},
    {5,5,4,6,2,4,3,2,0,3},
    {3,4,5,3,6,2,5,4,3,0}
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

// Select next job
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

// Construct job sequence
void constructTour(int tour[],double &time){
    bool visited[N]={false};

    int current=0;
    tour[0]=0;
    visited[0]=true;
    time=0;

    for(int i=1;i<N;i++){

        int next=selectNext(current,visited);

        tour[i]=next;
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
void deposit(int tour[],double time){
    for(int i=0;i<N-1;i++){
        int a=tour[i];
        int b=tour[i+1];

        pheromone[a][b]+=Q/time;
    }
}

int main(){

    srand(1);
    initialize();

    int bestTour[N];
    double bestTime=999999;

    cout<<"Job Scheduling using ACO\n";

    // ACO iterations
    for(int it=0;it<ITER;it++){

        int tours[ANT][N];
        double times[ANT];

        for(int a=0;a<ANT;a++){

            constructTour(tours[a],times[a]);

            if(times[a]<bestTime){

                bestTime=times[a];

                for(int j=0;j<N;j++){
                    bestTour[j]=tours[a][j];
                }
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++){
            deposit(tours[a],times[a]);
        }

        cout<<"Iteration "<<it+1
            <<" Best Time: "<<bestTime<<endl;
    }

    cout<<"\nBest Job Sequence:\n";

    for(int i=0;i<N;i++){
        cout<<bestTour[i]+1;

        if(i<N-1)
            cout<<" -> ";
    }

    cout<<"\nMinimum Production Time: "
        <<bestTime<<endl;

    return 0;
}
