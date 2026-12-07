
#include<iostream>
using namespace std;

#define N 6
#define D 8

// Starting time of each operation
int assignment[N];

// Possible starting times
int domain[D]={0,1,2,3,4,5,6,7};

// Operation names
string operation[N]={
    "O1","O2","O3","O4","O5","O6"
};

// Machine required by each operation
// 1 = M1, 2 = M2
int machine[N]={1,2,2,1,1,2};

// Processing time
int duration[N]={2,2,3,2,1,2};

// Job number
int job[N]={1,1,2,2,3,3};

// Check constraints
bool isSafe(int var,int value){

    // Check machine conflict
    for(int i=0;i<var;i++){

        if(machine[i]==machine[var]){

            int end1=assignment[i]+duration[i];
            int end2=value+duration[var];

            // Check overlapping operations
            if(value<end1 && assignment[i]<end2)
                return false;
        }
    }

    // Check precedence constraint
    // O2 must start after O1 finishes
    if(var==1){
        if(value<assignment[0]+duration[0])
            return false;
    }

    // O4 must start after O3 finishes
    if(var==3){
        if(value<assignment[2]+duration[2])
            return false;
    }

    // O6 must start after O5 finishes
    if(var==5){
        if(value<assignment[4]+duration[4])
            return false;
    }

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

    cout<<"Manufacturing Job Scheduling CSP\n";

    if(solve(0)){

        cout<<"\nValid Job Schedule:\n";

        for(int i=0;i<N;i++){

            cout<<operation[i]
                <<" -> Machine M"<<machine[i]
                <<" Start: "<<assignment[i]
                <<" End: "<<assignment[i]+duration[i]
                <<endl;
        }

        cout<<"\nSolution Found!\n";
    }
    else{

        cout<<"No valid schedule exists\n";
    }

    return 0;
}
