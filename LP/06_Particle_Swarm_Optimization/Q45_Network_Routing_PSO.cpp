
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define POP 4
#define N 8

double w=0.5,c1=1.5,c2=1.5;
double position[POP][N],velocity[POP][N],pbest[POP][N];
double pbestFit[POP],gbest[N],gbestFit=999999;

// Network link cost
int cost[10][10]={
    {0,4,3,0,0,0,0,0,0,0},
    {4,0,2,5,0,0,0,0,0,0},
    {3,2,0,0,4,0,0,0,0,0},
    {0,5,0,0,2,3,0,0,0,0},
    {0,0,4,2,0,2,5,0,0,0},
    {0,0,0,3,2,0,0,4,0,0},
    {0,0,0,0,5,0,0,2,3,0},
    {0,0,0,0,0,4,2,0,2,3},
    {0,0,0,0,0,0,3,2,0,2},
    {0,0,0,0,0,0,0,3,2,0}
};

// Simple fitness function
double fitness(double x[]){
    double total=0;

    for(int i=0;i<N-1;i++){
        int a=(int)x[i];
        int b=(int)x[i+1];

        if(a<0 || a>=10 || b<0 || b>=10)
            return 999999;

        if(cost[a][b]==0)
            return 999999;

        total+=cost[a][b];
    }

    return total;
}

void updatePbest(){
    for(int i=0;i<POP;i++){
        double f=fitness(position[i]);

        if(f<pbestFit[i]){
            pbestFit[i]=f;

            for(int j=0;j<N;j++)
                pbest[i][j]=position[i][j];
        }
    }
}

void updateGbest(){
    for(int i=0;i<POP;i++){
        if(pbestFit[i]<gbestFit){
            gbestFit=pbestFit[i];

            for(int j=0;j<N;j++)
                gbest[j]=pbest[i][j];
        }
    }
}

void updateVelocity(){
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){
            double r1=(double)rand()/RAND_MAX;
            double r2=(double)rand()/RAND_MAX;

            velocity[i][j]=w*velocity[i][j]
                +c1*r1*(pbest[i][j]-position[i][j])
                +c2*r2*(gbest[j]-position[i][j]);
        }
    }
}

void updatePosition(){
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){
            position[i][j]+=velocity[i][j];

            if(position[i][j]<0)
                position[i][j]=0;

            if(position[i][j]>9)
                position[i][j]=9;

            position[i][j]=(int)position[i][j];
        }
    }
}

int main(){
    srand(1);

    // Initialize particles with sample paths
    int paths[POP][N]={
        {0,1,2,4,5,7,8,9},
        {0,2,1,3,4,6,7,9},
        {0,1,3,4,5,7,8,9},
        {0,2,1,3,5,4,6,9}
    };

    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){
            position[i][j]=paths[i][j];
            velocity[i][j]=0;
            pbest[i][j]=position[i][j];
        }

        pbestFit[i]=fitness(position[i]);
    }

    updateGbest();

    cout<<"Network Routing Optimization using PSO\n";
    cout<<"Initial Best Cost: "<<gbestFit<<endl;

    // PSO iterations
    for(int it=0;it<50;it++){
        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();
    }

    cout<<"\nOptimized Network Path:\n";

    for(int i=0;i<N;i++)
        cout<<gbest[i]<<" ";

    cout<<"\nMinimum Routing Cost: "<<gbestFit<<endl;

    return 0;
}