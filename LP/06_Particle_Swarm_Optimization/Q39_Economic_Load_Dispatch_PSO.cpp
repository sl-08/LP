
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define POP 4
#define N 5
#define DEMAND 200

double w=0.5,c1=1.5,c2=1.5;

double minPower[N]={10,10,10,10,10};
double maxPower[N]={100,100,100,100,100};
double cost[N]={2,3,4,5,6};

double position[POP][N],velocity[POP][N],pbest[POP][N];
double pbestFit[POP],gbest[N],gbestFit=999999;

// Fitness function: minimize generation cost
double fitness(double x[]){
    double total=0,power=0;

    for(int i=0;i<N;i++){
        total+=cost[i]*x[i];
        power+=x[i];
    }

    if(power<DEMAND)
        total+=1000*(DEMAND-power);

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

            if(position[i][j]<minPower[j])
                position[i][j]=minPower[j];

            if(position[i][j]>maxPower[j])
                position[i][j]=maxPower[j];
        }
    }
}

int main(){

    srand(1);

    // Initialize particles
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){

            position[i][j]=minPower[j]+rand()%91;
            velocity[i][j]=(rand()%11)-5;
            pbest[i][j]=position[i][j];
        }

        pbestFit[i]=fitness(position[i]);
    }

    updateGbest();

    cout<<"Economic Load Dispatch using PSO\n";

    cout<<"Initial Best Cost: "<<gbestFit<<endl;

    // PSO iterations
    for(int it=0;it<50;it++){

        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();
    }

    cout<<"\nOptimal Power Distribution:\n";

    double totalPower=0;

    for(int i=0;i<N;i++){
        cout<<"Generator "<<i+1<<" : "<<gbest[i]<<endl;
        totalPower+=gbest[i];
    }

    cout<<"Total Power Generated: "<<totalPower<<endl;
    cout<<"Minimum Generation Cost: "<<gbestFit<<endl;

    return 0;
}