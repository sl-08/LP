#include<iostream>
using namespace std;
#define N 5
#define S 4
#define ROOMS 3

string course[N]={"AI","CN","DBMS","OS","ML"};
char faculty[N]={'A','B','A','C','B'};
int group[N]={1,1,2,2,3};
int slot[N],room[N];

bool isSafe(int c,int t,int r){
    int count=0;
    for(int i=0;i<c;i++){
        if(slot[i]==t){
            count++;
            if(faculty[i]==faculty[c] || group[i]==group[c]) return false;
        }
        if(slot[i]==t && room[i]==r) return false;
    }
    return count<ROOMS;
}
bool solve(int c){
    if(c==N) return true;
    for(int t=1;t<=S;t++) for(int r=1;r<=ROOMS;r++){
        if(isSafe(c,t,r)){
            slot[c]=t; room[c]=r;
            if(solve(c+1)) return true;
            slot[c]=room[c]=-1;
        }
    }
    return false;
}
int main(){
    for(int i=0;i<N;i++) slot[i]=room[i]=-1;
    cout<<"College Timetable Generation using Backtracking Search\n";
    if(solve(0)){
        for(int t=1;t<=S;t++){
            cout<<"\nTime Slot "<<t<<":\n";
            for(int i=0;i<N;i++) if(slot[i]==t)
                cout<<"Room "<<room[i]<<" : "<<course[i]<<" (Faculty "<<faculty[i]<<", Group "<<group[i]<<")\n";
        }
        cout<<"\nTimetable Generated Successfully!";
    }else cout<<"No valid timetable exists";
    return 0;
}
