
#include<iostream>
#include<cstdlib>
using namespace std;

#define N 9
#define ANT 4
#define ITER 50

// Distance matrix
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

    distance+=cost[current][0];
}

int main(){
    initialize();

    int bestTour[N];
    double bestDistance=999999;

    cout<<"Tourist Route Recommendation using ACO\n";

    for(int it=0;it<ITER;it++){

        for(int a=0;a<ANT;a++){

            int tour[N];
            double distance;

            constructTour(tour,distance);

            if(distance<bestDistance){
                bestDistance=distance;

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

            pheromone[a][b]+=1.0/bestDistance;
            pheromone[b][a]+=1.0/bestDistance;
        }

        pheromone[bestTour[N-1]][0]+=1.0/bestDistance;
        pheromone[0][bestTour[N-1]]+=1.0/bestDistance;
    }

    cout<<"Best Tourist Route: ";

    for(int i=0;i<N;i++)
        cout<<bestTour[i]<<" -> ";

    cout<<"0";

    cout<<"\nMinimum Distance: "<<bestDistance<<endl;

    return 0;
}