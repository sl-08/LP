
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 9
#define ANT 4
#define ITER 50

double cost[N][N]={
    {0,4,2,7,3,8,6,5,9},
    {4,0,5,3,6,7,4,8,5},
    {2,5,0,6,4,3,7,5,8},
    {7,3,6,0,5,4,8,6,7},
    {3,6,4,5,0,7,3,4,6},
    {8,7,3,4,7,0,5,6,4},
    {6,4,7,8,3,5,0,2,5},
    {5,8,5,6,4,6,2,0,3},
    {9,5,8,7,6,4,5,3,0}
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

// Construct tourist tour
void constructTour(int tour[],double &distance){
    bool visited[N]={false};

    int current=0;
    tour[0]=0;
    visited[0]=true;
    distance=0;

    for(int i=1;i<N;i++){

        int next=selectNext(current,visited);

        tour[i]=next;
        visited[next]=true;

        distance+=cost[current][next];
        current=next;
    }

    // Return to starting location
    distance+=cost[current][0];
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
void deposit(int tour[],double distance){

    for(int i=0;i<N-1;i++){
        int a=tour[i];
        int b=tour[i+1];

        pheromone[a][b]+=Q/distance;
        pheromone[b][a]+=Q/distance;
    }

    // Deposit pheromone on return path
    int last=tour[N-1];

    pheromone[last][0]+=Q/distance;
    pheromone[0][last]+=Q/distance;
}

int main(){

    srand(1);
    initialize();

    int bestTour[N];
    double bestDistance=999999;

    cout<<"Tourist Route Recommendation using ACO\n";

    // ACO iterations
    for(int it=0;it<ITER;it++){

        int tours[ANT][N];
        double distances[ANT];

        for(int a=0;a<ANT;a++){

            constructTour(tours[a],distances[a]);

            if(distances[a]<bestDistance){

                bestDistance=distances[a];

                for(int j=0;j<N;j++){
                    bestTour[j]=tours[a][j];
                }
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++){
            deposit(tours[a],distances[a]);
        }

        cout<<"Iteration "<<it+1
            <<" Best Distance: "<<bestDistance<<endl;
    }

    cout<<"\nBest Tourist Route:\n";

    for(int i=0;i<N;i++){
        cout<<bestTour[i]<<" -> ";
    }

    cout<<"0";

    cout<<"\nMinimum Distance: "
        <<bestDistance<<endl;

    return 0;
}
