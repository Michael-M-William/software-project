#include <iostream>
#include "history.h"
#include <vector>
#include "image.h"

using namespace std;

history::history() 
{
    current_state = new unsigned char [total];
    for(long long i  ; i< total ; i++)
    {current_state[i] = img[i]; }
}

void history::store_state(unsigned char* before_change)
{
    if (before_change == nullptr || total <= 0 || max_states == 0)
        return;

    // Copy the image into a new buffer.
    unsigned char* snapshot = new unsigned char[total];

    for (long long i = 0; i < total; i++)
        snapshot[i] = before_change[i];

    // Remove the oldest state if history is full.
    if (UndoFlow.size() >= max_states)
    {
        delete[] UndoFlow.front();
        UndoFlow.erase(UndoFlow.begin());
    }

    // Add the new snapshot.
    UndoFlow.push_back(snapshot);

    // A new edit invalidates the redo history.
    for (auto state : RedoFlow)
        delete[] state;

    RedoFlow.clear();
}

bool history::undo()
{
    if(current_state == nullptr) {return false;}
    if(UndoFlow.empty()) 
    {
        cout<<"Undo Limit has been reached\n";
        return false;
    }
    RedoFlow.push_back(current_state);
    current_state = UndoFlow.back();
    UndoFlow.pop_back();

    return true;
}

bool history::redo()
{
    if(current_state == nullptr) {return false;}
    if(RedoFlow.empty())
    {
        cout<<"Redo Limit has been reached\n";
        return false;
    }
    UndoFlow.push_back(current_state);
    current_state = RedoFlow.back();
    RedoFlow.pop_back();

    return true;
}

bool history::can_undo()
{ return !UndoFlow.empty(); }

bool history::can_redo()
{ return !RedoFlow.empty(); }

unsigned char * history::get_current_state()
{ 
    return current_state;
}

//void history::set_current_state(unsigned char * recent) 
//{
//    current_state = recent ;
//}
