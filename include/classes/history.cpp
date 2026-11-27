#include <iostream>
#include "history.h"
#include <vector>
#include "image.h"

using namespace std;
/*image::history() 
{
    current_state = new unsigned char [total];
    for(long long i  ; i< total ; i++)
    {current_state[i] = img[i]; }
}*/

void image::store_state(unsigned char* before_change,int h , int w)
{
    if (before_change == nullptr  || max_states == 0)
        return;

    image_state* incoming_state = new image_state;
    int pixels_of_state = h*w*channels;
    incoming_state -> screen_shot = new unsigned char[pixels_of_state];
    for(int i = 0 ; i < pixels_of_state ; i++ )
    (incoming_state->screen_shot)[i]  = before_change[i];
    incoming_state -> hgt = h;
    incoming_state -> wdth = w;

    // Remove the oldest state if history is full.
    if (UndoFlow.size() >= max_states)
    {
        delete[] UndoFlow.front();
        UndoFlow.erase(UndoFlow.begin());
    }

    // Add the new snapshot.
    UndoFlow.push_back(incoming_state);

    // A new edit invalidates the redo history.
    for (auto state : RedoFlow)
        delete[] state;

    RedoFlow.clear();
}  
void image::store_state()
{           conv_1d_3d();
     store_state( current_state, height , width);
     conv_1d_3d();

}

bool image::undo()
{
    if(current_state == nullptr) {return false;}
    if(UndoFlow.empty()) 
    {
        cout<<"Undo Limit has been reached\n";
        return false;
    }

    image_state* removed_state = new image_state;    // set the snapshot for saving in redo 
    removed_state -> screen_shot = current_state;
    removed_state -> hgt = height;
    removed_state -> wdth = width;

    RedoFlow.push_back(removed_state);        //saved in redo
    removed_state = UndoFlow.back();          // the last prev snaphshot bacame the current
    current_state = removed_state -> screen_shot;    // set current state details
    height = removed_state -> hgt;
    width = removed_state ->wdth;
    construct_pix();
    UndoFlow.pop_back();                    // last prev degraded once

    return true;
}

bool image::redo()
{
    if(current_state == nullptr) {return false;}
    if(RedoFlow.empty())
    {
        cout<<"Redo Limit has been reached\n";
        return false;
    }

    image_state* restored_state = new image_state;
    restored_state -> screen_shot = current_state;
    restored_state -> hgt = height;
    restored_state -> wdth = width;

    UndoFlow.push_back(restored_state);
    restored_state = RedoFlow.back();
    current_state = restored_state -> screen_shot;
    height = restored_state ->hgt;
    width = restored_state -> wdth;
    construct_pix();
    RedoFlow.pop_back();

    return true;
}

bool image::can_undo()
{ return !UndoFlow.empty(); }

bool image::can_redo()
{ return !RedoFlow.empty(); }

unsigned char * image::get_current_state()
{ 
    return current_state;
}

void image::remove_changes()
{     
    set_selection();
    for(auto state : UndoFlow)
        delete[] state;
    UndoFlow.clear();

    for(auto state : RedoFlow)
        delete[] state;
    RedoFlow.clear();

    delete[] current_state;
    delete[] Slider;

    height = original_height;
    width = original_width;
    current_state = new unsigned char[height*width*channels];
    Slider = new unsigned char[height*width*channels];

    for(int i = 0 ; i < height*width*channels ; i++)
    { current_state[i] = img[i];
        Slider[i]=img[i];
    }
    construct_pix();
}
