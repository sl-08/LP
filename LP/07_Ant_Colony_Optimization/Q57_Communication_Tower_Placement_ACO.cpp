
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 8
#define ANT 4
#define ITER 50

double coverage[N]={30,40,35,50,45,30,40,50};
double cost[N]={10,15,12,20,18,10,15,20};

double pheromone[N];
double alpha=1,beta=2,rho=0.5,Q=1;

// Initialize pheromone
void initialize(){
    for(int i=0;i<N;i++)
        pheromone[i]=1;
}

// Select tower location
int selectNext(bool visited[]){
    int next=-1;
    double best=-1;

    for(int i=0;i<N;i++){
        if(!visited[i]){
            double heuristic=coverage[i]/cost[i];
            double score=pow(pheromone[i],alpha)
                        *pow(heuristic,beta);

            if(score>best){
                best=score;
                next=i;
            }
        }
    }
    return next;
}

// Construct tower placement solution
void constructTour(int tour[],double &fitnessValue){
    bool visited[N]={false};
    int totalCoverage=0;
    double totalCost=0;

    for(int i=0;i<3;i++){
        int next=selectNext(visited);

        tour[i]=next;
        visited[next]=true;

        totalCoverage+=coverage[next];
        totalCost+=cost[next];
    }

    fitnessValue=(double)totalCoverage/totalCost;
}

// Pheromone evaporation
void evaporate(){
    for(int i=0;i<N;i++)
        pheromone[i]*=(1-rho);
}

// Pheromone deposition
void deposit(int tour[],double value){
    for(int i=0;i<3;i++)
        pheromone[tour[i]]+=Q*value;
}

int main(){
    srand(1);
    initialize();

    int bestTour[3]={0};
    double bestFitness=-1;

    cout<<"Communication Tower Placement using ACO\n";

    for(int it=0;it<ITER;it++){
        int tours[ANT][3];
        double values[ANT];

        for(int a=0;a<ANT;a++){
            constructTour(tours[a],values[a]);

            if(values[a]>bestFitness){
                bestFitness=values[a];

                for(int j=0;j<3;j++)
                    bestTour[j]=tours[a][j];
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++)
            deposit(tours[a],values[a]);
    }

    int totalCoverage=0;
    int totalCost=0;

    cout<<"\nSelected Tower Locations:\n";

    for(int i=0;i<3;i++){
        cout<<"Tower "<<i+1<<" : Location "
            <<bestTour[i]+1<<endl;

        totalCoverage+=coverage[bestTour[i]];
        totalCost+=cost[bestTour[i]];
    }

    cout<<"\nTotal Coverage: "<<totalCoverage<<"%\n";
    cout<<"Total Installation Cost: "<<totalCost<<endl;

    return 0;
}
