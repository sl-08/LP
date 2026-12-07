#include<iostream>
#include<set>
using namespace std;
set<string> state;
bool has(string x){ return state.count(x); }

bool bookVenue(){
    if(!has("VENUE_NOT_BOOKED")) return false;
    state.erase("VENUE_NOT_BOOKED"); state.insert("VENUE_BOOKED");
    cout<<"Venue booked\n"; return true;
}
bool confirmSpeaker(){
    if(!has("SPEAKER_NOT_CONFIRMED")) return false;
    state.erase("SPEAKER_NOT_CONFIRMED"); state.insert("SPEAKER_CONFIRMED");
    cout<<"Speaker confirmed\n"; return true;
}
bool installEquipment(){
    if(!has("VENUE_BOOKED")) return false;
    state.erase("EQUIPMENT_NOT_INSTALLED"); state.insert("EQUIPMENT_INSTALLED");
    cout<<"Equipment installed\n"; return true;
}
bool sendInvitations(){
    if(!has("SPEAKER_CONFIRMED")) return false;
    state.erase("INVITATIONS_NOT_SENT"); state.insert("INVITATIONS_SENT");
    cout<<"Invitations sent\n"; return true;
}
bool prepareEvent(){
    if(!has("EQUIPMENT_INSTALLED") || !has("INVITATIONS_SENT")) return false;
    state.insert("EVENT_READY"); cout<<"Final event preparation completed\n"; return true;
}
int main(){
    state.insert("VENUE_NOT_BOOKED"); state.insert("SPEAKER_NOT_CONFIRMED");
    state.insert("EQUIPMENT_NOT_INSTALLED"); state.insert("INVITATIONS_NOT_SENT");
    cout<<"Technical Symposium - Partial Order Planning\n";
    // Venue and speaker tasks are independent; their dependent tasks follow.
    if(bookVenue() && confirmSpeaker() && installEquipment() && sendInvitations() && prepareEvent())
        cout<<"All Goals Achieved Successfully!";
    else cout<<"Planning Failed!";
    return 0;
}
