
#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

#define N 20
#define POP 4

int population[POP][N];

int fitness(int chromosome[]){
    int selected=0;

    for(int i=0;i<N;i++)
        selected+=chromosome[i];

    return 1000-selected*10;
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
    chromosome[a]=1-chromosome[a];
}

int main(){
    srand(1);

    // Initialize population
    for(int p=0;p<POP;p++)
        for(int i=0;i<N;i++)
            population[p][i]=(i+p)%2;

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

    cout<<"Feature Selection using Genetic Algorithm\n";

    cout<<"Best Feature Subset: ";
    int count=0;

    for(int i=0;i<N;i++){
        cout<<bestChromosome[i]<<" ";
        count+=bestChromosome[i];
    }

    cout<<"\nSelected Features: "<<count;
    cout<<"\nFitness Score: "<<bestFitness<<endl;

    return 0;
}
