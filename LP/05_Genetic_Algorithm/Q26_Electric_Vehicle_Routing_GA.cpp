
#include<iostream>
#include<cstdlib>
using namespace std;

#define N 10
#define POP 4

int population[POP][N];

// Energy required between locations
int energy[N+1][N+1]={
    {0,2,4,6,3,5,7,4,6,3,5},
    {2,0,3,5,4,6,3,5,7,4,6},
    {4,3,0,2,5,3,6,4,5,7,3},
    {6,5,2,0,3,4,5,6,3,4,5},
    {3,4,5,3,0,2,4,5,6,3,4},
    {5,6,3,4,2,0,3,4,5,6,2},
    {7,3,6,5,4,3,0,2,4,5,3},
    {4,5,4,6,5,4,2,0,3,5,4},
    {6,7,5,3,6,5,4,3,0,2,5},
    {3,4,7,4,3,6,5,5,2,0,3},
    {5,6,3,5,4,2,3,4,5,3,0}
};

// Calculate total energy
int totalEnergy(int chromosome[]){

    int total=0;

    total+=energy[0][chromosome[0]];

    for(int i=0;i<N-1;i++)
        total+=energy[chromosome[i]][chromosome[i+1]];

    total+=energy[chromosome[N-1]][0];

    return total;
}

// Fitness function
int fitness(int chromosome[]){
    return 10000-totalEnergy(chromosome);
}

// Copy chromosome
void copyChromosome(int source[],int destination[]){

    for(int i=0;i<N;i++)
        destination[i]=source[i];
}

// Crossover
void crossover(int p1[],int p2[],int child[]){

    int used[N+1]={0},k=0;

    for(int i=0;i<N/2;i++){
        child[k]=p1[i];
        used[child[k]]=1;
        k++;
    }

    for(int i=0;i<N;i++){
        if(!used[p2[i]]){
            child[k]=p2[i];
            used[p2[i]]=1;
            k++;
        }
    }
}

// Mutation
void mutation(int chromosome[]){

    int a=rand()%N;
    int b=rand()%N;

    int temp=chromosome[a];
    chromosome[a]=chromosome[b];
    chromosome[b]=temp;
}

int main(){

    srand(1);

    // Initial population
    for(int p=0;p<POP;p++){
        for(int i=0;i<N;i++){
            population[p][i]=(i+p)%N+1;
        }
    }

    int generations=30;

    int bestChromosome[N];
    int bestFitness=-999999;

    for(int gen=0;gen<generations;gen++){

        // Selection
        for(int i=0;i<POP;i++){
            for(int j=i+1;j<POP;j++){

                if(fitness(population[j])>
                   fitness(population[i])){

                    int temp[N];

                    copyChromosome(population[i],temp);
                    copyChromosome(population[j],population[i]);
                    copyChromosome(temp,population[j]);
                }
            }
        }

        // Crossover and mutation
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

    // Find best solution
    for(int i=0;i<POP;i++){

        if(fitness(population[i])>bestFitness){

            bestFitness=fitness(population[i]);

            copyChromosome(population[i],bestChromosome);
        }
    }

    cout<<"Electric Vehicle Routing using GA\n";

    cout<<"Best Route: Warehouse -> ";

    for(int i=0;i<N;i++)
        cout<<bestChromosome[i]<<" -> ";

    cout<<"Warehouse\n";

    cout<<"Minimum Energy Consumption: "
        <<totalEnergy(bestChromosome);

    return 0;
}
