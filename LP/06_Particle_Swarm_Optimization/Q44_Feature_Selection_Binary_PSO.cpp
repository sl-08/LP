
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define POP 4
#define N 20

double w=0.5,c1=1.5,c2=1.5;
double position[POP][N],velocity[POP][N],pbest[POP][N];
double pbestFit[POP],gbest[N],gbestFit=-999999;

// Simple fitness function
double fitness(double x[]){
    int selected=0;
    for(int i=0;i<N;i++)
        selected+=x[i];

    return 100-selected;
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
            double v=1.0/(1.0+exp(-velocity[i][j]));
            double r=(double)rand()/RAND_MAX;

            if(r<v)
                position[i][j]=1;
            else
                position[i][j]=0;
        }
    }
}

int main(){
    srand(1);

    // Initialize particles
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){
            position[i][j]=rand()%2;
            velocity[i][j]=(rand()%11)-5;
            pbest[i][j]=position[i][j];
        }
        pbestFit[i]=fitness(position[i]);
    }

    updateGbest();

    cout<<"Feature Selection using Binary PSO\n";
    cout<<"Initial Best Fitness: "<<gbestFit<<endl;

    // PSO iterations
    for(int it=0;it<50;it++){
        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();
    }

    cout<<"\nOptimized Feature Subset:\n";

    int count=0;
    for(int i=0;i<N;i++){
        cout<<gbest[i]<<" ";
        if(gbest[i]==1) count++;
    }

    cout<<"\nSelected Features: "<<count<<endl;
    cout<<"Best Fitness: "<<gbestFit<<endl;

    return 0;
}