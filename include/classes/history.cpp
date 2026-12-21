#include <iostream>
#include "history.h"
#include <vector>
#include "image.h"

using namespace std;
/*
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

    // Remove the oldest state if History is full.
    if (UndoFlow.size() >= max_states)
    {
        delete[] UndoFlow.front();
        UndoFlow.erase(UndoFlow.begin());
    }

    // Add the new snapshot.
    UndoFlow.push_back(incoming_state);

    // A new edit invalidates the redo History.
    for (auto state : RedoFlow)
        delete[] state;

    RedoFlow.clear();
}  
void image::store_state()
{
     store_state( current_state, height , width);  // Save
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
    */


///////////////////////////////// History Class ////////////////////

void History::store_state(unsigned char* before_change, int h , int w, int c, int edit_type)
{
    if (before_change == nullptr  || max_states == 0)
        return;

    display_state* incoming_state = new display_state;
    long long pixels_of_state = h;
    pixels_of_state *= w;
    pixels_of_state *=c;
    incoming_state -> snapshot = new unsigned char[pixels_of_state];
    for(long long i = 0 ; i < pixels_of_state ; i++ )
    (incoming_state->snapshot)[i]  = before_change[i];
    incoming_state -> hgt = h;
    incoming_state -> wdth = w;
    incoming_state -> status = edit_type;

    // Remove the oldest state if History is full
    if (UndoFlow.size() >= max_states)
    {
        // if(UndoFlow.front() -> dupl > 0 )   // remove one dummy of the begin and decrement their number
        // {
        //     UndoFlow.front() -> dupl--;
        //     UndoFlow.front() -> dupl_limit--;
        // }
        // else        // first stored state wasnot dummy so delete immediatally
        // {
        delete[] UndoFlow.front()->snapshot;
        delete UndoFlow.front();
        UndoFlow.erase(UndoFlow.begin());
       // }
    }

    // Add the new state
    UndoFlow.push_back(incoming_state);


   // if(edit_type != Was_Dummy)
   // {
        for (auto state : RedoFlow)
        {
            delete[] state->snapshot;
            delete state;
        }        
        RedoFlow.clear();
  //  }
}  

bool History::undo(unsigned char*& present , int& h , int& w ,int& edit_type)
{
    if(present == nullptr) {cout<<"No Displayed Image!\n"; return false;}
    if( !can_undo() ) 
    {
        cout<<"Undo Limit has been reached\n";
        return false;
    }

    display_state* removed_state = new display_state;    // set the snapshot for saving in redo 
    removed_state -> snapshot = present;
    removed_state -> hgt = h;
    removed_state -> wdth = w;
    removed_state -> status = edit_type;

    RedoFlow.push_back(removed_state);        //saved in redo
         // present bacomes past

    present = UndoFlow.back() -> snapshot;    // set current state details
    h = UndoFlow.back() -> hgt;
    w = UndoFlow.back() ->wdth;
    edit_type = UndoFlow.back() -> status;
   // construct_pix();           // after each call for undo , redo you must reconstruct the image
    display_state* temp = UndoFlow.back();   // helps in deleting the popped state
    UndoFlow.pop_back();                    // last prev degraded once
    delete temp;
    return true;
}

bool History::redo(unsigned char*& past , int& h , int& w , int& edit_type)
{
    if(past == nullptr) {return false;}
    if( !can_redo() )
    {
        cout<<"Redo Limit has been reached\n";
        return false;
    }

    display_state* restored_state = new display_state;
    restored_state -> snapshot = past;
    restored_state -> hgt = h;
    restored_state -> wdth = w;
    restored_state -> status = edit_type;

    UndoFlow.push_back(restored_state);
        // past becomes present
    past = RedoFlow.back() -> snapshot;
    h = RedoFlow.back() ->hgt;
    w = RedoFlow.back() -> wdth;
    edit_type = RedoFlow.back() -> status;
    // construct_pix();           // after each call for undo , redo you must reconstruct the image
    display_state* temp = RedoFlow.back();
    RedoFlow.pop_back();
    delete temp;
    return true;
}

bool History::can_undo()
{ return !UndoFlow.empty(); }

bool History::can_redo()
{ return !RedoFlow.empty(); }

bool History::isDuplicate()
{
    if( can_undo() )
     return UndoFlow.back()->dupl > 0; 

    cout<<"No Stored States, so no Dummies :)\n";
    return false;
}

bool History::store_dummy()
{
    if(UndoFlow.empty())
    {
        cout<<" ""Store_dummy"" saved nothing due to empty history Stack\n";
        return false;
    }
    UndoFlow.back()-> dupl++;
    UndoFlow.back()-> dupl_limit++;
    return true;
}

bool History::wasDummy()    
{
    if(!UndoFlow.empty())
    {return UndoFlow.back()->dupl < UndoFlow.back()->dupl_limit;}
    cout<<" ""can_restore_dummy()"" error\n";
    return false; 
}

void History::remove_dummy()
{
    if( can_undo() )
    { UndoFlow.back()-> dupl--; return; }
    cout<<" ""isDuplicate"" , ""remove_dummy"" have Errors , this message shouldnot appear in the Logic wanted \n";
}

void History::clear_history()
{     
   // set_selection();
    for(auto state : UndoFlow)
    {
        delete[] state->snapshot;
        delete state; 
    }
    UndoFlow.clear();

    for(auto state : RedoFlow)
    {
        delete[] state->snapshot;
        delete state;
    }
    RedoFlow.clear();
}
// void image::store_dummy()
// {
//     if( ! history->store_dummy() )
//     {
//     // if no dummy stored ,store the displayed image and mark it as dummy for redo properly operation
//         history -> store_state(current_state,height,width,channels,Was_Dummy);  
//     }   
// }

void image::store_state(int editType )
{
    history -> store_state(current_state,height,width,channels,editType);
}

bool image::can_undo()
{ return history->can_undo(); }

bool image::can_redo()
{ return history->can_redo(); }

bool image::undo()
{
  //  if( history -> isDuplicate() ) { history -> remove_dummy(); return false;}

    history -> undo(current_state,height,width,edit_type);
    if(edit_type == Was_Resize ) {set_selection();}
   // set_selection(); 
  // if(pix != nullptr) { hlp.delete_3d_arr(pix,height,width,channels);}
    construct_pix();
    conv_1d_3d();
    return true;
}

bool image::redo()
{
   // if( history->wasDummy() || edit_type == Was_Dummy) { store_dummy(); return false;}
  // bool isResize = false;
   // if(edit_type == Was_Resize ) { isResize = true;}
     history -> redo(current_state,height,width,edit_type);
    
     //   set_selection();
    if(edit_type == Was_Resize ) {set_selection();}
   // if(pix != nullptr) { hlp.delete_3d_arr(pix,height,width,channels);}
    construct_pix();   // a resize was restored 
    conv_1d_3d();
    return true;
}

void image::remove_changes()
{            
    history -> clear_history();
    delete[] current_state;
    delete[] Slider;

    height = original_height;
    width = original_width;
    current_state = new unsigned char[height*width*channels];
    Slider = new unsigned char[height*width*channels];
    for(int i = 0 ; i < height*width*channels ; i++)
    { 
        current_state[i] = img[i];
        Slider[i]=img[i];
    }
    construct_pix();
}