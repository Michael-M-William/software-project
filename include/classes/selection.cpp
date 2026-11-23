#include "selection.h"
#include "image.h"
#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <algorithm>
#include <cmath>

using namespace std;

void image::reset_selection()           
{  
    selection_is_on = true;
    int big = max(height,width);
    for(int i = 0 ; i < big; i++)
     {  
        for(int j = 0 ; j < big ; j++)
         {pixel_is_selected[i][j] = 0 ;}
     }    
    return;     
}

void image::set_selection()         
{
    selection_is_on = false;
    polygon.clear();
    int big = max(height,width);
    for(int i = 0 ; i < big ; i++)
     {  
        for(int j = 0 ; j < big ; j++)
         {pixel_is_selected[i][j] = 1 ;}
     }    
    return;
}

bool image::reverse_selction()
{
    if( !selection_is_on ) {cout<<"NO Selection Applied\n"; return false;}

    int big = max(height,width);

    for(int i = 0 ; i < big ; i++)
     {  
        for(int j = 0 ; j < big ; j++)
         {pixel_is_selected[i][j] = !pixel_is_selected[i][j] ;}
     }    
    return true;
}

void image::narrow_magic_wand(int x, int y , int tolerance )
{
    if( x >= width || x < 0 || y >= height || y < 0) 
        {cout<<"Error bounds Accessing in narrow_magic_wand\n"; return;}
    reset_selection();
    conv_1d_3d();
    int pix_diff;
    queue<point> neighbour;    // stores indicies of connected points to ref point
    point ref;                  //reference point
    ref.x = x; ref.y =y;

    bool **visited = new bool*[height];

    for(int i =0 ; i < height ; ++i)
        visited[i] = new bool[width];

    for(int i = 0 ; i < height ; i++)
        for(int j = 0 ; j < width ; j++)
        {
            visited[i][j] = 0;
        }

    neighbour.push(ref);

    while( !neighbour.empty() )
    {
        point p;              // the point compared to ref 

        p.x = neighbour.front().x;         // setting point compared indices
        p.y = neighbour.front().y;
        neighbour.pop();
        pix_diff=0;

        for( int k = 0 ; k < channels ; k++)
            pix_diff = max( abs(pix[p.y][p.x][k]-pix[y][x][k]) , pix_diff );
        
        if( pix_diff > tolerance) { continue; }   // Invalid Point 

        pixel_is_selected[p.y][p.x] = 1;
        // setting directions

        int right = p.x + 1;
        int left = p.x - 1;
        int up = p.y -1;
        int down = p.y + 1;
        int x_curr = p.x;
        int y_curr = p.y;

        if( down < height && right < width  )
        {
            if( ! visited[down][right] )    // not selected before , that avoids infinte loop
            {
                visited[down][right] = 1;       // select it
                p.x = right; p.y = down;
                neighbour.push(p);     // compare its neighbours later
            }
        }
        if ( down < height )
        {
            if( ! visited[down][x_curr] )  
            {
               visited[down][x_curr] = 1;       
                p.x = x_curr; p.y = down;
                neighbour.push(p);     
            }
        }
        if ( down < height && left >= 0 )
        {
            if( ! visited[down][left] )  
            {
               visited[down][left] = 1;       
                p.x = left; p.y = down;
                neighbour.push(p);     
            }
        }

        ////////////////////// finished the row below , go to the row above ////////////

        if ( up >= 0 && right < width )
        {
            if( ! visited[up][right] )  
            {
               visited[up][right] = 1;       
                p.x = right; p.y = up;
                neighbour.push(p);     
            }
        }
        if ( up >= 0 )
        {
            if( ! visited[up][x_curr] )  
            {
               visited[up][x_curr] = 1;       
                p.x = x_curr; p.y = up;
                neighbour.push(p);     
            }
        }
        if ( up>=0 && left >= 0 )
        {
            if( ! visited[up][left] )  
            {
              visited[up][left] = 1;       
                p.x = left; p.y = up;
                neighbour.push(p);     
            }
        }

        ////////////// finished row above , go to check right and left neighbours ////////
        if ( right < width )
        {
            if( ! visited[y_curr][right] )  
            {
               visited[y_curr][right] = 1;       
                p.x = right; p.y = y_curr;
                neighbour.push(p);     
            }
        }
        if ( left >= 0 )
        {
            if( ! visited[y_curr][left] )  
            {
               visited[y_curr][left] = 1;       
                p.x = left; p.y = y_curr;
                neighbour.push(p);     
            }
        }

    }

    for(int i = 0 ; i< height ; i++)
        delete[] visited[i];
    delete[] visited;
    
}

void image::broad_magic_wand(int x , int y , int tolerance)
{
    reset_selection();
    conv_1d_3d();
    int pix_diff;                  // pixel color diff from ref point (y,x)
    for(int i = 0 ; i < height ; ++i)
    {
        for(int j =0 ; j < width ; ++j)
        {
            pix_diff=0;
            for(int k =0 ; k < 3 ; k++)
               { pix_diff = max(pix_diff,abs(pix[y][x][k]-pix[i][j][k])); }
            if(pix_diff <= tolerance)
                {pixel_is_selected[i][j] = 1;}
        }
    }

}

void image::rec_selection(int x1 , int y1 , int x2 , int y2)
{ 
    reset_selection();

   int y_max = y1 > y2 ? y1 : y2 ;
       y_max = min(height,y_max+1);
   int x_max = x1 > x2 ? x1 : x2 ;
       x_max = min(width,x_max+1);  
   int y_min = y1 < y2 ? y1 : y2 ;
       y_min = max(0,y_min);
   int x_min = x1 < x2 ? x1 : x2 ;
       x_min = max(0,x_min); 
       
   for(int i = y_min ; i < y_max ; i++)
   {
    for(int j= x_min ; j < x_max ; j++)
    {
        pixel_is_selected[i][j] = 1 ;
    }
   }
}

void image::circle_selection(int x0 , int y0 , int x1 , int y1)
    {
        reset_selection();
        //x0 , y0  are the center
        //x1 , y1 random point on the circumference
        int r_squared = (x0-x1)*(x0-x1) + (y0-y1)*(y0-y1) ;
        int r = round(sqrt(r_squared));
        int x_min = max(0,x0-r);  //j
        int y_min = max(0,y0-r);  //i
        int y_max = min(height,y0+r+1);
        int x_max = min(width,x0+r+1);

        // shaping bounds of the square holds the circle and looping to get points acheive circle equation

        for(int i = y_min ; i < y_max ; i++)    // moving around rows is on y-axis
        {
            for(int j = x_min ; j < x_max ; j++ ) //moving around coloms is on x-axis
            {
                int d = (j-x0)*(j-x0) + (i-y0)*(i-y0) ; //point distance from center
                if( d <= r_squared )
                    {pixel_is_selected[i][j] = 1 ;}
            }
        }
        return;
    }
void image::add_point(int x , int y)
{
    point p; p.x = x ; p.y = y; polygon.push_back(p);   
}


void  image::polygon_selection()
{
    reset_selection();
    if( polygon.size() < 3 ) { cout<<"At least 3 non-straight Points needed !\n"; return ;}
    if( !isLine() ) {return;}

    for(int i = 0 ; i < polygon.size() ; i++)
    {
        point p1 = polygon[i];
        point p2 = polygon[(i+1)%polygon.size()];
        draw_line( p1.x  ,p1.y , p2.x , p2.y );
       
    }
     fill_area();
}

bool image::isLine()
{
    return true;
}

void image::draw_line(int x1 , int y1 , int x2 , int y2)
{
    int dx = abs(x2-x1);      //  dx = ∆j
    int dy = abs(y2-y1);      //  dy = ∆i

    int xdir = x2 > x1 ? 1 : -1 ;
    if( x1 == x2 ) { xdir = 0 ;}    // xdir is the direction of horizontal movement ( j axis ) 
    
    int ydir = y2 > y1 ? 1 : -1 ;
    if( y2 == y1 ) { ydir = 0 ;}   // ydir is the direction of movement on the vertical axis ( i axis )
    
    int err = dx - dy ;      // error factor of Bresenham algorihtm

    pixel_is_selected[y1][x1] = 1;  //starting pixel is always true , so i made it true before making any modifications in axes
    while( x1 != x2 || y1 != y2)
    {
        int e = 2 * err ;
        if( e > -dy)
        {
            err -= dy;
            x1 += xdir ;
        }
        if( e < dx )
        {
            err += dx;
            y1 += ydir ;
        }
        pixel_is_selected[y1][x1] = 1;
    }
    return;
}

void image::fill_area() 
{

    for(int i = 0 ; i < height ; i++)  // moving around each row
    {
        int left = 0 , right = width-1 ;  
        bool l = 0 , r = 0;               

        while(right>=left)
        {
            // find first one followed by a zero from both sides
            
            if(pixel_is_selected[i][left] && !pixel_is_selected[i][left+1] )  
            {
                 l=1 ;
            }

            if(pixel_is_selected[i][right] && !pixel_is_selected[i][right-1] )
            {
                r =1 ;
            }
            
            // if both sides are true that means we are on the outer boundries and going in
            // if this state comes again we are on boundries but going out
            // so exit loop and wait for the same state again 
            // what means we fill if we get this state in an odd number

            while(r && l && right>=left )           
            {
                     pixel_is_selected[i][left++]=1;

                     pixel_is_selected[i][right--]=1;
                      if(pixel_is_selected[i][left] && !pixel_is_selected[i][left+1] )  
                                 l=0 ;
                      if(pixel_is_selected[i][right] && !pixel_is_selected[i][right-1] )
                          r =0 ;
            }

            // if only one side is true make it stop and wait for the another to be true
            // we start filling only if we are on the boundries from both sides

            if( !l ) {left++;}
            if( !r ) {right--;}    
        }
    }
    return; 
}

void image::show_selected()
{
    if( !selection_is_on ) { cout<<"No Selection Applied\n"; return;}
    store_state(current_state,height,width);
    conv_1d_3d();
    for(int i = 0 ; i < height ; i++)
     for(int j =0 ; j < width ; j++)
        for(int k = 0 ; k < channels ; k++)
            if( !pixel_is_selected[i][j] )
                pix[i][j][k] = 255;        // not selected becomes white area
    conv_to_1d();
}

void image::hide_selected()
{
    if(  mask_is_on ) { mask_is_on = false; conv_to_1d(); }
    else cout<<"Mask is Already Hidden!\n";
}






