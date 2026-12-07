
#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

#define N 8
#define POP 4

// Each chromosome represents 4 sensor positions (x,y)
int population[POP][N];

int fitness(int chromosome[]){
    int coverage=0;
    int sensors=0;

    for(int i=0;i<N;i+=2){
        sensors++;

        // Simple sample coverage calculation
        coverage+=10;

        if(i>=2){
            int distance=abs(chromosome[i]-chromosome[i-2])
                        +abs(chromosome[i+1]-chromosome[i-1]);

            if(distance<10)
                coverage-=3;
        }
    }

    return coverage-sensors*2;
}

void copyChromosome(int source[],int destination[]){
    for(int i=0;i<N;i++)
        destination[i]=source[i];
}

void crossover(int p1[],int p2[],int child[]){
    int point=N/2;

    for(int i=0;i<N;i++)
        child[i]=(i<point)?p1[i]:p2[i];
}

void mutation(int chromosome[]){
    int a=rand()%N;
    chromosome[a]=rand()%101;
}

int main(){
    srand(1);

    // Initialize population
    for(int p=0;p<POP;p++)
        for(int i=0;i<N;i++)
            population[p][i]=10+(p*7+i*3)%51;

    int generations=30;
    int bestChromosome[N],bestFitness=-999999;

    for(int gen=0;gen<generations;gen++){

        // Selection
        for(int i=0;i<POP;i++)
            for(int j=i+1;j<POP;j++)
                if(fitness(population[j])>fitness(population[i])){
                    int temp[N];
                    copyChromosome(population[i],temp);
                    copyChromosome(population[j],population[i]);
                    copyChromosome(temp,population[j]);
                }

        // Crossover and Mutation
        int newPop[POP][N];

        copyChromosome(population[0],newPop[0]);
        copyChromosome(population[1],newPop[1]);

        crossover(population[0],population[1],newPop[2]);
        crossover(population[1],population[0],newPop[3]);

        mutation(newPop[2]);
        mutation(newPop[3]);

        for(int i=0;i<POP;i++)
            copyChromosome(newPop[i],population[i]);
    }

    // Find best chromosome
    for(int i=0;i<POP;i++)
        if(fitness(population[i])>bestFitness){
            bestFitness=fitness(population[i]);
            copyChromosome(population[i],bestChromosome);
        }

    cout<<"Wireless Sensor Placement using Genetic Algorithm\n";

    cout<<"Optimized Sensor Positions:\n";

    for(int i=0;i<N;i+=2)
        cout<<"Sensor "<<i/2+1<<": ("
            <<bestChromosome[i]<<","
            <<bestChromosome[i+1]<<")"<<endl;

    cout<<"Fitness Score: "<<bestFitness<<endl;

    return 0;
}