#pragma once
#include <vector>
#include "image.h"

using namespace std;
class History {

private :

    bool first_was_dummy;
    struct display_state       // the needed details for the image displayed
    {
        unsigned char *snapshot;
        int hgt;
        int wdth;
        int status;
        int dupl;             // (duplicate) if continuous sequence of states is identical don't save but increase the count
        int dupl_limit;       // informs redo when to stop restoring dummies
        display_state() : dupl(0) , dupl_limit(0) {}
    };
   // unsigned char *current_state ;    // the image currently displayed
   // unsigned char *Slider;    // the image currently displayed
    vector<display_state*> UndoFlow ;    //stores images forward sequence
    vector<display_state*> RedoFlow;   // stores  images backward sequence
    const int max_states = 25 ;
    
public :

    History() : first_was_dummy(0) {}
    ~History() { clear_history(); }
    bool isDuplicate();
    bool store_dummy();
    bool wasDummy();
    void remove_dummy();
    unsigned char * get_current_state();
   //void set_current_state(unsigned char* recent);  // use it after applying any edit implementation
    void store_state(unsigned char *recent, int h , int w, int c, int edit_type);    // use it before applying any edit implementation !!
   // void store_state();
   // bool undo();     // for GUI
    bool undo(unsigned char *& present, int& h , int& w, int& edit_type);
   // bool redo();     // for GUI
    bool redo(unsigned char *& past , int& h , int& w, int& edit_type);
    bool can_undo();   
    bool can_redo();   

    void clear_history();    //Resets the image
    
};