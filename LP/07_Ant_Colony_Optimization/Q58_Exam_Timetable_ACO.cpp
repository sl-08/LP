
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 10
#define ANT 4
#define ITER 50
#define SLOTS 5

int conflict[N][N]={
    {0,1,0,1,0,0,0,0,0,0},
    {1,0,1,0,0,0,0,0,0,0},
    {0,1,0,1,1,0,0,0,0,0},
    {1,0,1,0,0,1,0,0,0,0},
    {0,0,1,0,0,1,0,0,0,0},
    {0,0,0,1,1,0,1,0,0,0},
    {0,0,0,0,0,1,0,1,0,0},
    {0,0,0,0,0,0,1,0,1,0},
    {0,0,0,0,0,0,0,1,0,1},
    {0,0,0,0,0,0,0,0,1,0}
};

double pheromone[N][SLOTS];
double alpha=1,beta=2,rho=0.5,Q=1;

// Initialize pheromone
void initialize(){
    for(int i=0;i<N;i++)
        for(int j=0;j<SLOTS;j++)
            pheromone[i][j]=1;
}

// Select time slot
int selectNext(int subject,bool visited[]){
    int next=-1;
    double best=-1;

    for(int i=0;i<SLOTS;i++){
        if(!visited[i]){
            double score=pheromone[subject][i];

            if(score>best){
                best=score;
                next=i;
            }
        }
    }
    return next;
}

// Calculate fitness based on conflicts
double fitness(int timetable[]){
    double conflicts=0;

    for(int i=0;i<N;i++)
        for(int j=i+1;j<N;j++)
            if(conflict[i][j] &&
               timetable[i]==timetable[j])
                conflicts++;

    return conflicts;
}

// Construct timetable
void constructTour(int tour[],double &value){
    bool visited[SLOTS]={false};

    for(int i=0;i<N;i++){
        int slot=selectNext(i,visited);

        if(slot==-1)
            slot=rand()%SLOTS;

        tour[i]=slot;
    }

    value=fitness(tour);
}

// Pheromone evaporation
void evaporate(){
    for(int i=0;i<N;i++)
        for(int j=0;j<SLOTS;j++)
            pheromone[i][j]*=(1-rho);
}

// Pheromone deposition
void deposit(int tour[],double value){
    for(int i=0;i<N;i++)
        pheromone[i][tour[i]]+=Q/(1+value);
}

int main(){
    srand(1);
    initialize();

    int bestTour[N]={0};
    double bestFitness=999999;

    cout<<"Examination Timetable Optimization using ACO\n";

    for(int it=0;it<ITER;it++){
        int tours[ANT][N];
        double values[ANT];

        for(int a=0;a<ANT;a++){
            constructTour(tours[a],values[a]);

            if(values[a]<bestFitness){
                bestFitness=values[a];

                for(int j=0;j<N;j++)
                    bestTour[j]=tours[a][j];
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++)
            deposit(tours[a],values[a]);
    }

    cout<<"\nOptimized Examination Timetable:\n";

    for(int i=0;i<N;i++)
        cout<<"Subject "<<i+1
            <<" : Time Slot "<<bestTour[i]+1<<endl;

    cout<<"\nTotal Examination Conflicts: "
        <<bestFitness<<endl;

    return 0;
}