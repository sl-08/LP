
#include<iostream>
#include<cstdlib>
using namespace std;

#define N 10
#define ANT 4
#define ITER 50

double cost[N][N]={
    {0,4,2,0,0,0,0,0,0,0},
    {4,0,1,5,0,0,0,0,0,0},
    {2,1,0,0,3,6,0,0,0,0},
    {0,5,0,0,2,0,4,0,0,0},
    {0,0,3,2,0,1,0,5,0,0},
    {0,0,6,0,1,0,2,0,4,0},
    {0,0,0,4,0,2,0,3,0,6},
    {0,0,0,0,5,0,3,0,1,2},
    {0,0,0,0,0,4,0,1,0,3},
    {0,0,0,0,0,0,6,2,3,0}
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
        if(cost[current][i]>0 && !visited[i]){
            double score=pheromone[current][i]/cost[current][i];

            if(score>best){
                best=score;
                next=i;
            }
        }
    }
    return next;
}

bool constructRoute(int route[],int &count,double &total){
    bool visited[N]={false};

    int current=0;
    route[0]=0;
    visited[0]=true;
    count=1;
    total=0;

    while(current!=N-1){
        int next=selectNext(current,visited);

        if(next==-1) return false;

        total+=cost[current][next];
        route[count++]=next;
        visited[next]=true;
        current=next;
    }
    return true;
}

int main(){
    initialize();

    int bestRoute[N];
    int bestCount=0;
    double bestCost=999999;

    cout<<"Network Routing using ACO\n";

    for(int it=0;it<ITER;it++){

        for(int a=0;a<ANT;a++){

            int route[N],count;
            double total;

            if(constructRoute(route,count,total)){
                if(total<bestCost){
                    bestCost=total;
                    bestCount=count;

                    for(int i=0;i<count;i++)
                        bestRoute[i]=route[i];
                }
            }
        }

        // Pheromone evaporation
        for(int i=0;i<N;i++)
            for(int j=0;j<N;j++)
                pheromone[i][j]*=0.5;

        // Pheromone update
        if(bestCost<999999){
            for(int i=0;i<bestCount-1;i++){
                int a=bestRoute[i];
                int b=bestRoute[i+1];

                pheromone[a][b]+=1.0/bestCost;
                pheromone[b][a]+=1.0/bestCost;
            }
        }
    }

    cout<<"Best Network Path: ";

    for(int i=0;i<bestCount;i++){
        cout<<bestRoute[i];
        if(i<bestCount-1) cout<<" -> ";
    }

    cout<<"\nMinimum Routing Cost: "<<bestCost<<endl;

    return 0;
}