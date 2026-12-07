
#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

#define N 8
#define POP 4

int population[POP][N];

// Fitness function
int fitness(int chromosome[]){
    int total=0;
    for(int i=0;i<N;i++)
        total+=(chromosome[i]+1)*(i+2);

    return 10000-total;
}

// Copy chromosome
void copyChromosome(int source[],int destination[]){
    for(int i=0;i<N;i++)
        destination[i]=source[i];
}

// Crossover
void crossover(int p1[],int p2[],int child[]){
    int used[N]={0},k=0;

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

    // Initialize population
    for(int p=0;p<POP;p++)
        for(int i=0;i<N;i++)
            population[p][i]=(i+p)%N;

    int generations=30;
    int bestChromosome[N];
    int bestFitness=-999999;

    // Genetic Algorithm
    for(int gen=0;gen<generations;gen++){

        // Selection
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

    cout<<"Network Routing using Genetic Algorithm\n";

    cout<<"Best Route: ";
    for(int i=0;i<N;i++)
        cout<<bestChromosome[i]+1<<" ";

    cout<<"\nFitness Score: "<<bestFitness<<endl;

    return 0;
}