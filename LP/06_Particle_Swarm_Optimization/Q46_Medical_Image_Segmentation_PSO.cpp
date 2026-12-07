
#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

#define POP 4
#define N 3

double w=0.5,c1=1.5,c2=1.5;
double position[POP][N],velocity[POP][N],pbest[POP][N];
double pbestFit[POP],gbest[N],gbestFit=-1;

// Sample image pixel intensities
int pixels[10]={20,25,30,40,80,90,120,150,200,220};

// Simple fitness function
double fitness(double x[]){
    double total=0;

    for(int i=0;i<10;i++){
        if(pixels[i]<=x[0])
            total+=1;
        else if(pixels[i]<=x[1])
            total+=2;
        else if(pixels[i]<=x[2])
            total+=3;
        else
            total+=4;
    }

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

            if(position[i][j]<0)
                position[i][j]=0;

            if(position[i][j]>255)
                position[i][j]=255;
        }
    }
}

int main(){
    srand(1);

    // Initialize particles
    for(int i=0;i<POP;i++){
        for(int j=0;j<N;j++){
            position[i][j]=rand()%256;
            velocity[i][j]=rand()%11-5;
            pbest[i][j]=position[i][j];
        }

        pbestFit[i]=fitness(position[i]);
    }

    updateGbest();

    cout<<"Medical Image Segmentation using PSO\n";
    cout<<"Initial Best Fitness: "<<gbestFit<<endl;

    // PSO iterations
    for(int it=0;it<50;it++){
        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();
    }

    cout<<"\nOptimized Thresholds:\n";

    for(int i=0;i<N;i++)
        cout<<"Threshold "<<i+1<<" : "<<gbest[i]<<endl;

    cout<<"Best Fitness: "<<gbestFit<<endl;

    // Display segmented image values
    cout<<"\nOriginal Image Pixels:\n";
    for(int i=0;i<10;i++)
        cout<<pixels[i]<<" ";

    cout<<"\nSegmented Image:\n";

    for(int i=0;i<10;i++){
        if(pixels[i]<=gbest[0])
            cout<<"1 ";
        else if(pixels[i]<=gbest[1])
            cout<<"2 ";
        else if(pixels[i]<=gbest[2])
            cout<<"3 ";
        else
            cout<<"4 ";
    }

    cout<<endl;

    return 0;
}