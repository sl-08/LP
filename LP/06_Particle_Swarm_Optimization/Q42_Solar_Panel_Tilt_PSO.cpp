
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define POP 4
#define N 1
#define MIN_VALUE 0
#define MAX_VALUE 90

double w=0.5,c1=1.5,c2=1.5;

double position[POP][N],velocity[POP][N],pbest[POP][N];
double pbestFit[POP],gbest[N],gbestFit=-1;

// Simple fitness function
double fitness(double x[]){
    return 100-abs(45-(int)x[0]);
}

// Update personal best
void updatePbest(){
    for(int i=0;i<POP;i++){
        double f=fitness(position[i]);

        if(f>pbestFit[i]){
            pbestFit[i]=f;

            for(int j=0;j<N;j++)
                pbest[i][j]=position[i][j];
        }
    }
}

// Update global best
void updateGbest(){
    for(int i=0;i<POP;i++){
        if(pbestFit[i]>gbestFit){
            gbestFit=pbestFit[i];

            for(int j=0;j<N;j++)
                gbest[j]=pbest[i][j];
        }
    }
}

// Update velocity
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

// Update position
void updatePosition(){
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){

            position[i][j]+=velocity[i][j];

            if(position[i][j]<MIN_VALUE)
                position[i][j]=MIN_VALUE;

            if(position[i][j]>MAX_VALUE)
                position[i][j]=MAX_VALUE;
        }
    }
}

int main(){

    srand(1);

    // Initialize particles
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){

            position[i][j]=rand()%91;
            velocity[i][j]=(rand()%11)-5;
            pbest[i][j]=position[i][j];
        }

        pbestFit[i]=fitness(position[i]);
    }

    updateGbest();

    cout<<"Solar Panel Tilt Angle Optimization using PSO\n";

    cout<<"Initial Best Fitness: "<<gbestFit<<endl;

    // PSO iterations
    for(int it=0;it<50;it++){

        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();
    }

    cout<<"\nOptimized Tilt Angle: "<<gbest[0]<<" degrees"<<endl;
    cout<<"Maximum Energy Fitness: "<<gbestFit<<endl;

    return 0;
}