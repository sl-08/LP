
#include<iostream>
using namespace std;

#define N 6
#define D 5

int assignment[N];

int domain[D] = {1,2,3,4,5};

string course[N] = {
    "AI","CN","DBMS","OS","ML","Course6"
};

int students[N] = {50,70,90,110,130,55};

int capacity[D] = {60,80,100,120,150};

// Check constraints
bool isSafe(int var,int value) {

    // Check classroom capacity
    if(capacity[value-1] < students[var])
        return false;

    // Check classroom already assigned
    for(int i=0;i<var;i++) {
        if(assignment[i] == value)
            return false;
    }

    return true;
}

// Backtracking
bool solve(int var) {

    if(var == N)
        return true;

    for(int i=0;i<D;i++) {

        int value = domain[i];

        if(isSafe(var,value)) {

            assignment[var] = value;

            if(solve(var+1))
                return true;

            assignment[var] = -1;
        }
    }

    return false;
}

int main() {

    for(int i=0;i<N;i++)
        assignment[i] = -1;

    cout<<"Classroom Allocation CSP\n";

    if(solve(0)) {

        cout<<"\nValid Classroom Allocation:\n";

        for(int i=0;i<N;i++) {

            cout<<course[i]
                <<" -> Classroom R"
                <<assignment[i]
                <<" (Capacity: "
                <<capacity[assignment[i]-1]
                <<", Students: "
                <<students[i]<<")\n";
        }

        cout<<"\nSolution Found!\n";
    }
    else {
        cout<<"No valid assignment exists\n";
    }

    return 0;
}