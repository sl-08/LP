
#include<iostream>
using namespace std;

#define N 10
#define D 5

// Assignment of vehicles to locations
int assignment[N];

// Available vehicles
int domain[D]={1,2,3,4,5};

string location[N]={
    "L1","L2","L3","L4","L5",
    "L6","L7","L8","L9","L10"
};

// Vehicle capacities
int capacity[D]={100,150,200,120,180};

// Delivery load at each location
int load[N]={30,40,50,60,20,30,40,50,30,40};

// Delivery time windows
int startTime[N]={8,9,8,10,8,9,10,8,9,10};
int endTime[N]={12,13,12,14,11,13,14,12,13,14};

// Check constraints
bool isSafe(int var,int value){

    int v=value-1;

    // Check vehicle capacity
    int total=load[var];

    for(int i=0;i<var;i++){

        if(assignment[i]==value)
            total+=load[i];
    }

    if(total>capacity[v])
        return false;

    // Check delivery time restriction
    if(startTime[var]>endTime[var])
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

    cout<<"Delivery Vehicle Assignment CSP\n";

    if(solve(0)){

        cout<<"\nValid Delivery Assignment:\n";

        for(int i=0;i<N;i++){

            cout<<location[i]
                <<" -> Vehicle V"<<assignment[i]
                <<" (Load: "<<load[i]
                <<", Time: "<<startTime[i]
                <<"-"<<endTime[i]<<")"
                <<endl;
        }

        cout<<"\nSolution Found!\n";
    }
    else{

        cout<<"No valid assignment exists\n";
    }

    return 0;
}
