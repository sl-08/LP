
#include<iostream>
#include<cstdlib>
using namespace std;

#define N 8
#define POP 4

int population[POP][N];

// Productivity matrix
int productivity[N][N]={
    {9,5,6,7,4,8,3,6},
    {6,9,5,4,8,3,7,5},
    {5,7,9,6,3,8,4,7},
    {8,4,6,9,5,7,3,6},
    {4,6,7,5,9,3,8,6},
    {7,5,4,8,6,9,3,5},
    {5,8,6,4,7,5,9,6},
    {6,4,8,5,7,6,3,9}
};

// Fitness function
int fitness(int chromosome[]){

    int total=0;

    for(int i=0;i<N;i++)
        total+=productivity[i][chromosome[i]];

    return total;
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

    // Initial population
    for(int p=0;p<POP;p++){
        for(int i=0;i<N;i++){
            population[p][i]=(i+p)%N;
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

    cout<<"Employee Task Assignment using GA\n";

    cout<<"Best Assignment:\n";

    for(int i=0;i<N;i++){
        cout<<"Employee "<<i+1
            <<" -> Task "<<bestChromosome[i]+1
            <<endl;
    }

    cout<<"Maximum Productivity: "<<bestFitness<<endl;

    return 0;
}