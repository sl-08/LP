
#include<iostream>
#include<cstdlib>
using namespace std;

#define N 10
#define POP 4

int population[POP][N];

// Fitness function
int fitness(int chromosome[]){

    int conflicts=0;

    for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++){

            if(chromosome[i]==chromosome[j])
                conflicts++;
        }
    }

    return 1000-conflicts*20;
}

// Copy chromosome
void copyChromosome(int source[],int destination[]){

    for(int i=0;i<N;i++)
        destination[i]=source[i];
}

// Crossover
void crossover(int p1[],int p2[],int child[]){

    int point=N/2;

    for(int i=0;i<N;i++)
        child[i]=(i<point)?p1[i]:p2[i];
}

// Mutation
void mutation(int chromosome[]){

    int a=rand()%N;

    chromosome[a]=rand()%5+1;
}

int main(){

    // Initial population
    for(int p=0;p<POP;p++){
        for(int i=0;i<N;i++){
            population[p][i]=(i+p)%5+1;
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

    cout<<"Examination Timetable using GA\n";

    cout<<"Best Timetable:\n";

    for(int i=0;i<N;i++){

        cout<<"Subject "<<i+1
            <<" -> Time Slot "
            <<bestChromosome[i]<<endl;
    }

    cout<<"Fitness Score: "<<bestFitness<<endl;

    return 0;
}
