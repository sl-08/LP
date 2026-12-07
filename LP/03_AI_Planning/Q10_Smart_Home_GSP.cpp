#include<iostream>
#include<set>
using namespace std;
set<string> state;
bool has(string x){ return state.count(x); }

bool switchLights(){
    if(!has("LIGHTS_OFF")) return false;
    state.erase("LIGHTS_OFF"); state.insert("LIGHTS_ON");
    cout<<"Lights switched ON\n"; return true;
}
bool switchAC(){
    if(!has("AC_OFF")) return false;
    state.erase("AC_OFF"); state.insert("AC_ON");
    cout<<"Air conditioning switched ON\n"; return true;
}
bool unlockDoor(){
    if(!has("DOOR_LOCKED")) return false;
    state.erase("DOOR_LOCKED"); state.insert("DOOR_UNLOCKED");
    cout<<"Main door unlocked\n"; return true;
}
bool openCurtains(){
    if(!has("CURTAINS_CLOSED")) return false;
    state.erase("CURTAINS_CLOSED"); state.insert("CURTAINS_OPEN");
    cout<<"Curtains opened\n"; return true;
}
int main(){
    state.insert("LIGHTS_OFF"); state.insert("AC_OFF");
    state.insert("DOOR_LOCKED"); state.insert("CURTAINS_CLOSED");
    cout<<"Smart Home Preparation - Goal Stack Planning\n";
    if(switchLights() && switchAC() && unlockDoor() && openCurtains())
        cout<<"All Goals Achieved Successfully!";
    else cout<<"Planning Failed!";
    return 0;
}
