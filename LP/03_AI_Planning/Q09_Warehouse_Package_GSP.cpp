#include<iostream>
#include<set>
using namespace std;
set<string> state;
bool has(string x){ return state.count(x); }

bool pickup(){
    if(!has("ROBOT_AT_A") || !has("PACKAGE_AT_A") || !has("HAND_EMPTY")) return false;
    state.erase("PACKAGE_AT_A"); state.erase("HAND_EMPTY");
    state.insert("HOLDING_PACKAGE");
    cout<<"Package picked up\n"; return true;
}
bool moveToLoading(){
    if(!has("ROBOT_AT_A") || !has("HOLDING_PACKAGE")) return false;
    state.erase("ROBOT_AT_A"); state.insert("ROBOT_AT_LOADING");
    cout<<"Robot moved to loading area\n"; return true;
}
bool loadPackage(){
    if(!has("ROBOT_AT_LOADING") || !has("HOLDING_PACKAGE")) return false;
    state.erase("ROBOT_AT_LOADING"); state.erase("HOLDING_PACKAGE");
    state.insert("PACKAGE_ON_VEHICLE");
    cout<<"Package loaded on vehicle\n"; return true;
}
int main(){
    state.insert("ROBOT_AT_A"); state.insert("PACKAGE_AT_A"); state.insert("HAND_EMPTY");
    cout<<"Warehouse Package Delivery - Goal Stack Planning\n";
    if(pickup() && moveToLoading() && loadPackage() && has("PACKAGE_ON_VEHICLE"))
        cout<<"Goal Achieved Successfully!";
    else cout<<"Planning Failed!";
    return 0;
}
