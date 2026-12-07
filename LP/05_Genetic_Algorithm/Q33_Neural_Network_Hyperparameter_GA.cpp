
#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

#define N 4
#define POP 4

// Chromosome: learning rate, hidden layers,
// neurons and batch size
int population[POP][N];

int fitness(int chromosome[]){
    int score=0;

    score+=100-chromosome[0];
    score+=chromosome[1]*10;
    score+=chromosome[2];
    score+=100-chromosome[3];

    return score;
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

    if(a==0)
        chromosome[a]=1+rand()%10;
    else if(a==1)
        chromosome[a]=1+rand()%5;
    else if(a==2)
        chromosome[a]=10+rand()%91;
    else
        chromosome[a]=16+rand()%113;
}

int main(){
    srand(1);

    // Initialize population
    for(int p=0;p<POP;p++){
        population[p][0]=1+p;
        population[p][1]=1+p%3;
        population[p][2]=20+p*10;
        population[p][3]=16+p*16;
    }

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

    cout<<"Neural Network Hyperparameter Optimization using Genetic Algorithm\n";

    cout<<"Best Hyperparameters:\n";
    cout<<"Learning Rate: "<<bestChromosome[0]<<endl;
    cout<<"Hidden Layers: "<<bestChromosome[1]<<endl;
    cout<<"Number of Neurons: "<<bestChromosome[2]<<endl;
    cout<<"Batch Size: "<<bestChromosome[3]<<endl;

    cout<<"Fitness Score: "<<bestFitness<<endl;

    return 0;
}