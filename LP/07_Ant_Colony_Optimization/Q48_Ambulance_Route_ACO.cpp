
#include<iostream>
#include<cstdlib>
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

int main(){
    srand(1);
    initialize();

    int bestRoute[N];
    double bestTime=999999;

    cout<<"Ambulance Route Optimization using ACO\n";

    for(int it=0;it<ITER;it++){
        for(int a=0;a<ANT;a++){

            int route[N];
            double time;

            constructRoute(route,time);

            if(time<bestTime){
                bestTime=time;
                for(int i=0;i<N;i++)
                    bestRoute[i]=route[i];
            }
        }

        // Pheromone evaporation
        for(int i=0;i<N;i++)
            for(int j=0;j<N;j++)
                pheromone[i][j]*=0.5;

        // Pheromone update
        if(bestTime<999999){
            for(int i=0;i<N-1;i++){
                int a=bestRoute[i];
                int b=bestRoute[i+1];

                pheromone[a][b]+=1.0/bestTime;
                pheromone[b][a]+=1.0/bestTime;
            }
        }
    }

    cout<<"Best Ambulance Route: ";

    for(int i=0;i<N && bestRoute[i]!=0 || i==0;i++){
        cout<<bestRoute[i]<<" -> ";
        if(bestRoute[i]==N-1) break;
    }

    cout<<"END";
    cout<<"\nMinimum Travelling Time: "<<bestTime<<endl;

    return 0;
}
