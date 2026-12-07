
#include<iostream>
using namespace std;

#define N 5
#define D 12

int assignment[N];

int domain[D] = {
    1,2,3,4,5,6,7,8,9,10,11,12
};

string subject[N] = {
    "AI",
    "CN",
    "DBMS",
    "OS",
    "ML"
};

// Conflict matrix
int conflict[N][N] = {
    {0,1,1,0,0},
    {1,0,0,1,0},
    {1,0,0,1,0},
    {0,1,1,0,1},
    {0,0,0,1,0}
};

// Check constraints
bool isSafe(int var,int value) {

    for(int i=0;i<N;i++) {

        if(conflict[var][i] == 1 &&
           assignment[i] == value) {

            return false;
        }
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

    cout<<"University Examination Timetable CSP\n";

    if(solve(0)) {

        cout<<"\nValid Examination Timetable:\n";

        for(int i=0;i<N;i++) {

            int day = (assignment[i]-1)/4 + 1;
            int slot = (assignment[i]-1)%4 + 1;

            cout<<subject[i]
                <<" -> Day "<<day
                <<", Slot "<<slot<<endl;
        }

        cout<<"\nSolution Found!\n";
    }
    else {

        cout<<"No valid timetable exists\n";
    }

    return 0;
}