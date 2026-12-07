
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 8
#define ANT 4
#define ITER 50

double cost[N][N];
double energy[N][N];
double pheromone[N][N];

double alpha=1,beta=2,rho=0.5,Q=1;
double battery=20;

// Initialize distance, energy and pheromone
void initialize(){

    double d[N][N]={
        {0,5,8,0,0,0,0,0},
        {5,0,3,6,0,0,0,0},
        {8,3,0,4,7,0,0,0},
        {0,6,4,0,2,5,0,0},
        {0,0,7,2,0,3,6,0},
        {0,0,0,5,3,0,4,7},
        {0,0,0,0,6,4,0,3},
        {0,0,0,0,0,7,3,0}
    };

    double e[N][N]={
        {0,3,5,0,0,0,0,0},
        {3,0,2,4,0,0,0,0},
        {5,2,0,3,5,0,0,0},
        {0,4,3,0,1,3,0,0},
        {0,0,5,1,0,2,4,0},
        {0,0,0,3,2,0,3,5},
        {0,0,0,0,4,3,0,2},
        {0,0,0,0,0,5,2,0}
    };

    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            cost[i][j]=d[i][j];
            energy[i][j]=e[i][j];
            pheromone[i][j]=1;
        }
}

// Select next location based on pheromone and battery
int selectNext(int current,bool visited[],double remaining){
    int next=-1;
    double best=-1;

    for(int i=0;i<N;i++){
        if(!visited[i] && cost[current][i]>0 &&
           energy[current][i]<=remaining){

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

// Construct a feasible route
void constructTour(int tour[],double &length){
    bool visited[N]={false};
    int current=0;

    tour[0]=0;
    visited[0]=true;
    length=0;

    double remaining=battery;
    int k=1;

    while(current!=N-1 && k<N){

        int next=selectNext(current,visited,remaining);

        if(next==-1){
            // Recharge at charging stations 1, 3 and 5
            if(current==1 || current==3 || current==5){
                remaining=battery;
                next=selectNext(current,visited,remaining);
            }
        }

        if(next==-1) break;

        remaining-=energy[current][next];

        // Recharge after reaching a charging station
        if(next==1 || next==3 || next==5)
            remaining=battery;

        length+=cost[current][next];

        current=next;
        tour[k++]=current;
        visited[current]=true;
    }

    // Mark unused positions
    for(int i=k;i<N;i++)
        tour[i]=-1;
}

// Pheromone evaporation
void evaporate(){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            pheromone[i][j]*=(1-rho);
}

// Pheromone deposition
void deposit(int tour[],double length){
    if(length==0) return;

    for(int i=0;i<N-1;i++){
        int a=tour[i],b=tour[i+1];

        if(a!=-1 && b!=-1){
            pheromone[a][b]+=Q/length;
            pheromone[b][a]+=Q/length;
        }
    }
}

int main(){
    srand(1);
    initialize();

    int bestTour[N];
    for(int i=0;i<N;i++)
        bestTour[i]=-1;

    double bestDistance=999999;

    cout<<"Electric Vehicle Route Planning using ACO\n";

    for(int it=0;it<ITER;it++){

        int tours[ANT][N];
        double lengths[ANT];

        for(int a=0;a<ANT;a++){

            constructTour(tours[a],lengths[a]);

            // Accept only routes reaching destination
            if(tours[a][N-1]==N-1 &&
               lengths[a]<bestDistance){

                bestDistance=lengths[a];

                for(int j=0;j<N;j++)
                    bestTour[j]=tours[a][j];
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++)
            if(tours[a][N-1]==N-1)
                deposit(tours[a],lengths[a]);
    }

    cout<<"Best Route: ";

    if(bestDistance==999999){
        cout<<"No feasible route found\n";
    }
    else{
        for(int i=0;i<N && bestTour[i]!=-1;i++){
            cout<<bestTour[i];

            if(bestTour[i]!=N-1)
                cout<<" -> ";
        }

        cout<<"\nMinimum Distance: "<<bestDistance<<endl;
    }

    return 0;
}