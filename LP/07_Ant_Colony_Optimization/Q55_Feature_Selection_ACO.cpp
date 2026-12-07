
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 20
#define ANT 4
#define ITER 50

double pheromone[N];
double alpha=1,beta=2,rho=0.5,Q=1;

// Sample feature importance values
double importance[N]={
    9,8,7,2,1,9,3,8,2,1,
    7,9,2,1,8,3,9,2,7,1
};

// Initialize pheromone
void initialize(){
    for(int i=0;i<N;i++)
        pheromone[i]=1;
}

// Select whether to include a feature
int selectNext(int i){
    double probability=pheromone[i]/(pheromone[i]+1);
    double r=(double)rand()/RAND_MAX;

    return (r<probability)?1:0;
}

// Fitness function
double fitness(int tour[]){
    double accuracy=0;
    int selected=0;

    for(int i=0;i<N;i++){
        if(tour[i]==1){
            accuracy+=importance[i];
            selected++;
        }
    }

    if(selected==0) return 0;

    accuracy=70+(accuracy/99.0)*25;

    return accuracy-0.3*selected;
}

// Construct feature subset
void constructTour(int tour[],double &value){
    for(int i=0;i<N;i++)
        tour[i]=selectNext(i);

    // Ensure at least one feature is selected
    bool selected=false;

    for(int i=0;i<N;i++)
        if(tour[i]==1) selected=true;

    if(!selected)
        tour[rand()%N]=1;

    value=fitness(tour);
}

// Pheromone evaporation
void evaporate(){
    for(int i=0;i<N;i++)
        pheromone[i]*=(1-rho);
}

// Pheromone deposition
void deposit(int tour[],double value){
    for(int i=0;i<N;i++)
        if(tour[i]==1)
            pheromone[i]+=Q/value;
}

int main(){
    srand(1);
    initialize();

    int bestTour[N]={0};
    double bestFitness=-999999;

    cout<<"Feature Selection using ACO\n";

    for(int it=0;it<ITER;it++){

        int tours[ANT][N];
        double values[ANT];

        for(int a=0;a<ANT;a++){

            constructTour(tours[a],values[a]);

            if(values[a]>bestFitness){
                bestFitness=values[a];

                for(int j=0;j<N;j++)
                    bestTour[j]=tours[a][j];
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++)
            deposit(tours[a],values[a]);
    }

    cout<<"\nSelected Features:\n";

    int count=0;

    for(int i=0;i<N;i++){
        if(bestTour[i]==1){
            cout<<"Feature "<<i+1<<" ";
            count++;
        }
    }

    cout<<"\n\nTotal Selected Features: "<<count;
    cout<<"\nBest Fitness: "<<bestFitness<<endl;

    return 0;
}