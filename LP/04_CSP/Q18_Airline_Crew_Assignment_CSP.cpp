
#include<iostream>
using namespace std;

#define N 5
#define D 4

int assignment[N];

int domain[D]={1,2,3,4};

string flight[N]={"F1","F2","F3","F4","F5"};

string crew[D]={"C1","C2","C3","C4"};

// Flight starting times
int start[N]={8,9,11,13,15};

// Flight durations
int duration[N]={2,2,2,2,2};

// Qualification matrix
// 1 = Qualified, 0 = Not qualified
int qualified[N][D]={
    {1,1,1,1},
    {1,1,1,1},
    {1,1,1,1},
    {1,1,1,1},
    {1,1,1,1}
};

// Availability matrix
int available[N][D]={
    {1,1,1,1},
    {1,1,1,1},
    {1,1,1,1},
    {1,1,1,1},
    {1,1,1,1}
};

int maxDuty=4;

// Check whether two flights overlap
bool overlap(int a,int b){

    int endA=start[a]+duration[a];
    int endB=start[b]+duration[b];

    return start[a]<endB && start[b]<endA;
}

// Check constraints
bool isSafe(int var,int value){

    int c=value-1;

    // Check qualification
    if(qualified[var][c]==0)
        return false;

    // Check availability
    if(available[var][c]==0)
        return false;

    int totalDuty=duration[var];

    for(int i=0;i<var;i++){

        if(assignment[i]==value){

            // Same crew cannot work overlapping flights
            if(overlap(i,var))
                return false;

            totalDuty+=duration[i];
        }
    }

    // Check maximum duty hours
    if(totalDuty>maxDuty)
        return false;

    return true;
}

// Backtracking
bool solve(int var){

    if(var==N)
        return true;

    for(int i=0;i<D;i++){

        int value=domain[i];

        if(isSafe(var,value)){

            assignment[var]=value;

            if(solve(var+1))
                return true;

            assignment[var]=-1;
        }
    }

    return false;
}

int main(){

    for(int i=0;i<N;i++)
        assignment[i]=-1;

    cout<<"Airline Crew Assignment CSP\n";

    if(solve(0)){

        cout<<"\nValid Crew Assignment:\n";

        for(int i=0;i<N;i++){

            cout<<flight[i]
                <<" -> "<<crew[assignment[i]-1]
                <<endl;
        }

        cout<<"\nSolution Found!\n";
    }
    else{

        cout<<"No valid assignment exists\n";
    }

    return 0;
}
