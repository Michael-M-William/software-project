#pragma once
#include <iostream>
#include <vector>
#include "image.h"

using namespace std;
class history {
    private :

    unsigned char *current_state ;    // the image currently displayed
    vector <unsigned char*> UndoFlow ;    //stores images forward sequence
    vector <unsigned char*> RedoFlow;   // stores  images backward sequence
    const int max_states = 10 ;
    friend class image;
    public :

    history();
    unsigned char * get_current_state();
   //void set_current_state(unsigned char* recent);  // use it after applying any edit implementation
    void store_state(unsigned char * recent);    // use it before applying any edit implementation !!
    bool undo();     // undo change
    bool redo();     // redo removed change
    bool can_undo();   // for GUI
    bool can_redo();   // for GUI
    //void remove_changes();
    
};