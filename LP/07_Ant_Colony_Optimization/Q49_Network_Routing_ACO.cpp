
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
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

// Construct network route
bool constructRoute(int route[],int &count,double &total){
    bool visited[N]={false};

    int current=0;
    route[0]=0;
    visited[0]=true;
    count=1;
    total=0;

    while(current!=N-1){

        int next=selectNext(current,visited);

        if(next==-1){
            return false;
        }

        total+=cost[current][next];

        route[count++]=next;
        visited[next]=true;

        current=next;
    }

    return true;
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
void deposit(int route[],int count,double total){
    if(total>=999999) return;

    for(int i=0;i<count-1;i++){
        int a=route[i];
        int b=route[i+1];

        pheromone[a][b]+=Q/total;
        pheromone[b][a]+=Q/total;
    }
}

int main(){

    srand(1);
    initialize();

    int bestRoute[N];
    int bestCount=0;
    double bestCost=999999;

    cout<<"Network Routing using ACO\n";

    // ACO iterations
    for(int it=0;it<ITER;it++){

        int routes[ANT][N];
        int counts[ANT];
        double totals[ANT];

        for(int a=0;a<ANT;a++){

            if(constructRoute(routes[a],counts[a],totals[a])){

                if(totals[a]<bestCost){

                    bestCost=totals[a];
                    bestCount=counts[a];

                    for(int j=0;j<bestCount;j++){
                        bestRoute[j]=routes[a][j];
                    }
                }
            }
        }

        evaporate();

        for(int a=0;a<ANT;a++){
            deposit(routes[a],counts[a],totals[a]);
        }

        cout<<"Iteration "<<it+1
            <<" Best Cost: "<<bestCost<<endl;
    }

    cout<<"\nBest Network Path:\n";

    for(int i=0;i<bestCount;i++){
        cout<<bestRoute[i];

        if(i<bestCount-1)
            cout<<" -> ";
    }

    cout<<"\nMinimum Routing Cost: "
        <<bestCost<<endl;

    return 0;
}
