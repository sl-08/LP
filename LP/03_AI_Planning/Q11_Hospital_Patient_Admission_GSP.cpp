#include<iostream>
#include<set>
using namespace std;
set<string> state;
bool has(string x){ return state.count(x); }

bool registerPatient(){
    if(!has("NOT_REGISTERED")) return false;
    state.erase("NOT_REGISTERED"); state.insert("REGISTERED");
    cout<<"Patient registered\n"; return true;
}
bool examinePatient(){
    if(!has("REGISTERED") || !has("NOT_EXAMINED")) return false;
    state.erase("NOT_EXAMINED"); state.insert("EXAMINED");
    cout<<"Medical examination completed\n"; return true;
}
bool allocateBed(){
    if(!has("EXAMINED") || !has("BED_NOT_ALLOCATED")) return false;
    state.erase("BED_NOT_ALLOCATED"); state.insert("BED_ALLOCATED");
    cout<<"Bed allocated\n"; return true;
}
bool confirmAdmission(){
    if(!has("BED_ALLOCATED")) return false;
    state.insert("ADMISSION_CONFIRMED");
    cout<<"Admission confirmed\n"; return true;
}
int main(){
    state.insert("NOT_REGISTERED"); state.insert("NOT_EXAMINED"); state.insert("BED_NOT_ALLOCATED");
    cout<<"Hospital Patient Admission - Goal Stack Planning\n";
    if(registerPatient() && examinePatient() && allocateBed() && confirmAdmission())
        cout<<"Patient Admission Goal Achieved!";
    else cout<<"Planning Failed!";
    return 0;
}
