
#include<iostream>
using namespace std;

#define N 6
#define D 3

int assignment[N];

int domain[D] = {1,2,3};

string employee[N] = {
    "E1","E2","E3","E4","E5","E6"
};

string shifts[D] = {
    "Morning","Afternoon","Night"
};

// Availability matrix
// 1 = Available, 0 = Not available
int availability[N][D] = {
    {1,1,0},
    {1,0,1},
    {0,1,1},
    {1,1,0},
    {0,1,1},
    {1,0,1}
};

// Minimum employees required
int minimum[D] = {2,2,2};

// Check constraints
bool isSafe(int var,int value) {

    // Check employee availability
    if(availability[var][value-1] == 0)
        return false;

    return true;
}

// Backtracking
bool solve(int var) {

    if(var == N) {

        int count[D] = {0};

        for(int i=0;i<N;i++)
            count[assignment[i]-1]++;

        // Check minimum staffing
        for(int i=0;i<D;i++) {
            if(count[i] < minimum[i])
                return false;
        }

        return true;
    }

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

    cout<<"Hospital Employee Shift Scheduling CSP\n";

    if(solve(0)) {

        cout<<"\nValid Shift Schedule:\n";

        int count[D] = {0};

        for(int i=0;i<N;i++) {

            cout<<employee[i]
                <<" -> "<<shifts[assignment[i]-1]
                <<endl;

            count[assignment[i]-1]++;
        }

        cout<<"\nShift Staffing:\n";

        for(int i=0;i<D;i++) {

            cout<<shifts[i]
                <<" : "<<count[i]<<" employees"
                <<endl;
        }

        cout<<"\nSolution Found!\n";
    }
    else {

        cout<<"No valid schedule exists\n";
    }

    return 0;
}