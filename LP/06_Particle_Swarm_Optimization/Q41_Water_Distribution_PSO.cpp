
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define POP 4
#define N 5

double w=0.5,c1=1.5,c2=1.5;

double demand[N]={20,30,25,15,10};
double capacity[N]={50,50,50,50,50};
double cost[N]={2,3,4,5,2};

double position[POP][N],velocity[POP][N],pbest[POP][N];
double pbestFit[POP],gbest[N],gbestFit=999999;

// Fitness function: minimize pumping energy
double fitness(double x[]){
    double total=0;

    for(int i=0;i<N;i++){
        total+=cost[i]*x[i];

        if(x[i]<demand[i])
            total+=1000*(demand[i]-x[i]);

        if(x[i]>capacity[i])
            total+=1000*(x[i]-capacity[i]);
    }

    return total;
}

// Update personal best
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

// Update global best
void updateGbest(){
    for(int i=0;i<POP;i++){
        if(pbestFit[i]<gbestFit){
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

            if(position[i][j]<0)
                position[i][j]=0;

            if(position[i][j]>capacity[j])
                position[i][j]=capacity[j];
        }
    }
}

int main(){

    srand(1);

    // Initialize particles randomly
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){

            position[i][j]=rand()%51;
            velocity[i][j]=(rand()%11)-5;
            pbest[i][j]=position[i][j];
        }

        pbestFit[i]=fitness(position[i]);
    }

    updateGbest();

    cout<<"Water Distribution Optimization using PSO\n";

    cout<<"Initial Best Fitness: "<<gbestFit<<endl;

    // PSO iterations
    for(int it=0;it<50;it++){

        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();
    }

    cout<<"\nOptimized Water Distribution:\n";

    for(int i=0;i<N;i++){
        cout<<"Area "<<i+1<<" : "<<gbest[i]<<endl;
    }

    cout<<"Minimum Pumping Energy: "<<gbestFit<<endl;

    return 0;
}