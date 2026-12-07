
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

#define N 5
#define ANT 4
#define ITER 50

double pheromone[N][256];
double alpha=1,beta=2,rho=0.5,Q=1;

// Sample image pixel intensities
int pixels[10]={20,30,40,80,90,120,150,180,210,240};

// Initialize pheromone
void initialize(){
    for(int i=0;i<N;i++)
        for(int j=0;j<256;j++)
            pheromone[i][j]=1;
}

// Select a threshold
int selectNext(int level,bool visited[]){
    int next=-1;
    double best=-1;

    for(int i=0;i<256;i++){
        if(!visited[i]){
            double score=pheromone[level][i];

            if(score>best){
                best=score;
                next=i;
            }
        }
    }
    return next;
}

// Calculate fitness using threshold values
double fitness(int threshold[]){
    double score=0;

    for(int i=0;i<N;i++)
        for(int j=0;j<10;j++)
            if(pixels[j]>threshold[i])
                score++;

    return score;
}

// Construct threshold combinations
void constructTour(int tour[],double &value){
    bool visited[256]={false};

    for(int i=0;i<N;i++){
        int next=selectNext(i,visited);
        tour[i]=next;
        visited[next]=true;
    }

    value=fitness(tour);
}

// Pheromone evaporation
void evaporate(){
    for(int i=0;i<N;i++)
        for(int j=0;j<256;j++)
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
    double bestFitness=-1;

    cout<<"Medical Image Segmentation using ACO\n";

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

    cout<<"\nOptimal Thresholds:\n";

    for(int i=0;i<N;i++)
        cout<<"Threshold "<<i+1<<" : "<<bestTour[i]<<endl;

    cout<<"Best Fitness: "<<bestFitness<<endl;

    cout<<"\nOriginal Image Pixels:\n";

    for(int i=0;i<10;i++)
        cout<<pixels[i]<<" ";

    cout<<"\n\nSegmented Image:\n";

    for(int i=0;i<10;i++){
        int region=0;

        for(int j=0;j<N;j++)
            if(pixels[i]>bestTour[j])
                region++;

        cout<<region<<" ";
    }

    return 0;
}