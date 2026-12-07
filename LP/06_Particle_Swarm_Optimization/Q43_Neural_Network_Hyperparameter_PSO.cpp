
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define POP 4
#define N 4

double w=0.5,c1=1.5,c2=1.5;
double position[POP][N],velocity[POP][N],pbest[POP][N];
double pbestFit[POP],gbest[N],gbestFit=-999999;

// Simple fitness function
double fitness(double x[]){
    double total=0;
    for(int i=0;i<N;i++) total+=x[i];
    return total;
}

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

void updateGbest(){
    for(int i=0;i<POP;i++){
        if(pbestFit[i]>gbestFit){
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

            if(position[i][j]<1)
                position[i][j]=1;

            if(position[i][j]>100)
                position[i][j]=100;
        }
    }
}

int main(){
    srand(1);

    // Initialize particles
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){
            position[i][j]=rand()%100+1;
            velocity[i][j]=rand()%11-5;
            pbest[i][j]=position[i][j];
        }
        pbestFit[i]=fitness(position[i]);
    }

    updateGbest();

    cout<<"Neural Network Hyperparameter Optimization using PSO\n";
    cout<<"Initial Best Fitness: "<<gbestFit<<endl;

    // PSO iterations
    for(int it=0;it<50;it++){
        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();
    }

    cout<<"\nOptimized Hyperparameters:\n";
    cout<<"Learning Rate: "<<gbest[0]/100<<endl;
    cout<<"Hidden Neurons: "<<(int)gbest[1]<<endl;
    cout<<"Batch Size: "<<(int)gbest[2]<<endl;
    cout<<"Hidden Layers: "<<(int)gbest[3]<<endl;

    cout<<"Best Fitness: "<<gbestFit<<endl;

    return 0;
}