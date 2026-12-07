
#include<iostream>
#include<cstdlib>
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

void initialize(){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            pheromone[i][j]=1;
}

int selectNext(int current,bool visited[]){
    int next=-1;
    double best=-1;

    for(int i=0;i<N;i++){
        if(!visited[i] && cost[current][i]>0){
            double score=pheromone[current][i]/cost[current][i];

            if(score>best){
                best=score;
                next=i;
            }
        }
    }
    return next;
}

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

int main(){
    initialize();

    int bestTour[N];
    double bestTime=999999;

    cout<<"Job Scheduling using ACO\n";

    for(int it=0;it<ITER;it++){

        for(int a=0;a<ANT;a++){

            int tour[N];
            double time;

            constructTour(tour,time);

            if(time<bestTime){
                bestTime=time;

                for(int i=0;i<N;i++)
                    bestTour[i]=tour[i];
            }
        }

        // Pheromone evaporation
        for(int i=0;i<N;i++)
            for(int j=0;j<N;j++)
                pheromone[i][j]*=0.5;

        // Pheromone deposition
        for(int i=0;i<N-1;i++){
            int a=bestTour[i];
            int b=bestTour[i+1];

            pheromone[a][b]+=1.0/bestTime;
        }
    }

    cout<<"Best Job Sequence: ";

    for(int i=0;i<N;i++)
        cout<<bestTour[i]+1<<" -> ";

    cout<<"END";

    cout<<"\nMinimum Production Time: "<<bestTime<<endl;

    return 0;
}