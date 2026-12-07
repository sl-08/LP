
#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

#define N 5
#define POP 4

int population[POP][N];

// Fitness function: smaller production time = higher fitness
int fitness(int chromosome[]){
    int total=0;
    for(int i=0;i<N;i++)
        total+=chromosome[i];

    return 1000-total;
}

// Copy chromosome
void copyChromosome(int source[],int destination[]){
    for(int i=0;i<N;i++)
        destination[i]=source[i];
}

// Crossover
void crossover(int p1[],int p2[],int child[]){
    int point=N/2;

    for(int i=0;i<N;i++){
        if(i<point)
            child[i]=p1[i];
        else
            child[i]=p2[i];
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

    // Initialize population
    for(int p=0;p<POP;p++)
        for(int i=0;i<N;i++)
            population[p][i]=(i+p)%5+1;

    int generations=30;
    int bestChromosome[N];
    int bestFitness=-999999;

    // Genetic Algorithm
    for(int gen=0;gen<generations;gen++){

        // Selection (sorting by fitness)
        for(int i=0;i<POP;i++){
            for(int j=i+1;j<POP;j++){
                if(fitness(population[j])>fitness(population[i])){
                    int temp[N];
                    copyChromosome(population[i],temp);
                    copyChromosome(population[j],population[i]);
                    copyChromosome(temp,population[j]);
                }
            }
        }

        int newPop[POP][N];

        // Elitism
        copyChromosome(population[0],newPop[0]);
        copyChromosome(population[1],newPop[1]);

        // Crossover
        crossover(population[0],population[1],newPop[2]);
        crossover(population[1],population[0],newPop[3]);

        // Mutation
        mutation(newPop[2]);
        mutation(newPop[3]);

        // Update population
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

    cout<<"Production Scheduling using Genetic Algorithm\n";

    cout<<"Best Production Schedule: ";
    for(int i=0;i<N;i++)
        cout<<bestChromosome[i]<<" ";

    cout<<"\nMinimum Production Time: "
        <<1000-bestFitness<<endl;

    cout<<"Fitness Score: "<<bestFitness<<endl;

    return 0;
}
