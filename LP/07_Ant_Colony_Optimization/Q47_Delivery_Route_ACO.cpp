
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 11
#define ANT 4
#define ITER 50

double cost[N][N];
double pheromone[N][N];

double alpha=1,beta=2,rho=0.5,Q=1;

// Initialize distance and pheromone
void initialize(){
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            cost[i][j]=(i==j)?0:(1+abs(i-j)*3+(i+j)%5);
            pheromone[i][j]=1;
        }
    }
}

// Select next location
int selectNext(int current,bool visited[]){
    int next=-1;
    double best=-1;

    for(int i=0;i<N;i++){
        if(!visited[i]){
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

// Construct ant route
void constructTour(int tour[],double &length){
    bool visited[N]={false};

    int current=0;
    tour[0]=0;
    visited[0]=true;
    length=0;

    for(int i=1;i<N;i++){
        int next=selectNext(current,visited);

        tour[i]=next;
        visited[next]=true;

        length+=cost[current][next];
        current=next;
    }

    length+=cost[current][0];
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
void deposit(int tour[],double length){
    for(int i=0;i<N-1;i++){
        int a=tour[i];
        int b=tour[i+1];

        pheromone[a][b]+=Q/length;
        pheromone[b][a]+=Q/length;
    }

    int last=tour[N-1];

    pheromone[last][0]+=Q/length;
    pheromone[0][last]+=Q/length;
}

int main(){
    srand(1);

    initialize();

    int bestTour[N];
    double bestDistance=999999;

    cout<<"Delivery Route Optimization using ACO\n";

    // ACO iterations
    for(int it=0;it<ITER;it++){

        int tours[ANT][N];
        double lengths[ANT];

        for(int a=0;a<ANT;a++){

            constructTour(tours[a],lengths[a]);

            if(lengths[a]<bestDistance){
                bestDistance=lengths[a];

                for(int j=0;j<N;j++)
                    bestTour[j]=tours[a][j];
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++)
            deposit(tours[a],lengths[a]);

        cout<<"Iteration "<<it+1
            <<" Best Distance: "<<bestDistance<<endl;
    }

    cout<<"\nOptimized Delivery Route:\n";

    for(int i=0;i<N;i++)
        cout<<bestTour[i]<<" -> ";

    cout<<"0";

    cout<<"\nMinimum Total Distance: "
        <<bestDistance<<endl;

    return 0;
}
