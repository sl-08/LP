
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define POP 4
#define N 20
#define VM 10

double w=0.5,c1=1.5,c2=1.5;

double position[POP][N];
double velocity[POP][N];
double pbest[POP][N];
double pbestFit[POP];
double gbest[N],gbestFit=999999;

// CPU and memory requirements of tasks
int cpu[N]={10,20,15,25,10,30,20,15,25,10,
            20,15,10,30,25,15,20,10,25,15};

int memory[N]={20,10,15,20,25,15,10,20,15,25,
               10,20,15,10,25,20,15,25,10,20};

// Fitness function: minimize load imbalance
double fitness(double x[]){
    double load[VM]={0};
    double total=0;

    for(int i=0;i<N;i++){
        int v=(int)x[i];
        load[v]+=cpu[i]+memory[i];
        total+=cpu[i]+memory[i];
    }

    double avg=total/VM;
    double imbalance=0;

    for(int i=0;i<VM;i++)
        imbalance+=abs((int)(load[i]-avg));

    return imbalance;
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

            if(position[i][j]>=VM)
                position[i][j]=VM-1;

            position[i][j]=(int)(position[i][j]+0.5);
        }
    }
}

int main(){
    srand(1);

    // Initialize particles
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){
            position[i][j]=rand()%VM;
            velocity[i][j]=0;
            pbest[i][j]=position[i][j];
        }

        pbestFit[i]=fitness(position[i]);
    }

    updateGbest();

    cout<<"Cloud Resource Allocation using PSO\n";

    cout<<"Initial Fitness: "<<gbestFit<<endl;

    // PSO iterations
    for(int it=0;it<50;it++){
        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();
    }

    cout<<"\nOptimized Task Allocation:\n";

    for(int i=0;i<N;i++)
        cout<<"Task "<<i+1<<" -> VM "
            <<(int)gbest[i]+1<<endl;

    cout<<"\nMinimum Load Imbalance: "
        <<gbestFit<<endl;

    return 0;
}