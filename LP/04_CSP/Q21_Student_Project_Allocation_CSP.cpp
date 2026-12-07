
#include<iostream>
using namespace std;

#define N 4
#define D 4

int assignment[N];

int domain[D]={1,2,3,4};

string project[N]={"AI Project","CN Project","DBMS Project","OS Project"};

// 1 = Group has required skills
// 0 = Group does not have required skills

int skills[N][D]={
    {1,0,0,0},
    {0,1,0,0},
    {0,0,1,0},
    {0,0,0,1}
};

bool isSafe(int var,int value){

    // Check required skills
    if(skills[var][value-1]==0)
        return false;

    // Check group is not already assigned
    for(int i=0;i<var;i++){
        if(assignment[i]==value)
            return false;
    }

    return true;
}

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

    cout<<"Student Project Allocation CSP\n";

    if(solve(0)){

        cout<<"\nValid Assignment:\n";

        for(int i=0;i<N;i++){
            cout<<project[i]
                <<" -> Group G"
                <<assignment[i]<<endl;
        }

        cout<<"\nSolution Found!";
    }
    else{
        cout<<"No valid assignment exists";
    }

    return 0;
}
