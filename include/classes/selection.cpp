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
   // selection_is_on = true;
   selected_pixels = 0;
   wand_is_on = false;
   int big = max(height,width);
    for(int i = 0 ; i < big; i++)
     {  
        for(int j = 0 ; j < big ; j++)
         {
            pixel_is_selected[i][j] = 0 ;
            mask[i*width*channels + j*channels + 3] = 0;
        }
     }    
    return;     
}

void image::set_selection()         
{
    selected_pixels = 0;
    selection_is_on = false;
    wand_is_on = false;
    polygon.clear();
    int big = max(height,width);
    for(int i = 0 ; i < big ; i++)
     {  
        for(int j = 0 ; j < big ; j++)
         {
            pixel_is_selected[i][j] = 1 ;
            mask[i*width*channels + j*channels + 3] = 0;
        }
     }  
    return;
}

bool image::reverse_selection()
{
    if( !selection_is_on && !wand_is_on ) {cout<<"NO Selection Applied\n"; return false;}
    selected_pixels = height*width - selected_pixels ;
    int big = max(height,width);
    for(int i = 0 ; i < big ; i++)
     {  
        for(int j = 0 ; j < big ; j++)
         {
            pixel_is_selected[i][j] = !pixel_is_selected[i][j] ;
            mask[i*width*channels + j*channels + 3] = pixel_is_selected[i][j] ? 100 : 0 ;
        }
     }   
    return true;
}

bool image::selection_is_applied()
{
    return selection_is_on || wand_is_on ;
}

void image::narrow_magic_wand(int x, int y , int tolerance )
{
    if( x >= width || x < 0 || y >= height || y < 0) 
        {cout<<"Error bounds Accessing in narrow_magic_wand\n"; return;}
    
    if( selection_is_on ) { reset_selection(); selection_is_on = false; }
    if( !wand_is_on ) {reset_selection();}
    wand_is_on = true;
    conv_1d_3d();

    queue<point> neighbour;    // stores indicies of connected points to ref point
    point ref(x,y);                  //reference point
    neighbour.push(ref);
    unsigned char r1,r2,g1,g2,b1,b2;
    r1 = pix[y][x][0];
    g1 = pix[y][x][1];
    b1 = pix[y][x][2];
    Lab p1 = RGB_to_Lab(r1, g1, b1);    // ref point in LAB

    bool **visited = new bool*[height];

    for(int i =0 ; i < height ; ++i)
        visited[i] = new bool[width];

    for(int i = 0 ; i < height ; i++)
        for(int j = 0 ; j < width ; j++)
        {
            visited[i][j] = false;
        }

    while( !neighbour.empty() )
    {
        point p;              // the point compared to ref 
        p.x = neighbour.front().x;         // setting point compared indices
        p.y = neighbour.front().y;
        r2 = pix[p.y][p.x][0];            // converting it to LAB 
        g2 = pix[p.y][p.x][1]; 
        b2 = pix[p.y][p.x][2];
        Lab p2 = RGB_to_Lab(r2, g2, b2);
        neighbour.pop();                   // no need for it now as we saved its indicies
       /* int  pix_diff=0;

        for( int k = 0 ; k < 3 ; k++)    // Transparency is not needed
            pix_diff = max( abs(pix[p.y][p.x][k]-pix[y][x][k]) , pix_diff );
        
        if( pix_diff > tolerance) { continue; }   // Invalid Point 
        */
        double dL = p1.L - p2.L;
        double da = p1.a - p2.a;
        double db = p1.b - p2.b;

        double distance_squared = dL*dL + da*da + db*db;

        if (distance_squared > tolerance * tolerance) { continue; }

        if( !pixel_is_selected[p.y][p.x] )
        {
            selected_pixels++;
            pixel_is_selected[p.y][p.x] = 1;
            mask[p.y*width*channels + p.x*channels +3 ] = 100;
        }
        
        // setting directions
        int right = p.x + 1;
        int left = p.x - 1;
        int up = p.y -1;
        int down = p.y + 1;

        for(int i = up ; i<= down ; i++)     // verical movement goes down
        {
         for(int j = left ; j<= right ; j++)   // horizontal movement goes right
         {
            if( i>=0 && i<height && j>=0 && j<width)     // check pixel location
            {
                if( !visited[i][j] )        // pixel wasn't stored before , to avoid infinite loop
                {
                    visited[i][j] = true ;      // mark pixel visited 
                    p.x = j; p.y = i;           // set pixel location in the image
                    neighbour.push(p);          // store it for later test
                }
            }
         }
        }
    }
    for(int i = 0 ; i< height ; i++)
        delete[] visited[i];
    delete[] visited;  
}

void image::broad_magic_wand(int x , int y , int tolerance)
{
    if( x >=width || x<0 || y>=height || y<0 ) { cout<<"Error bounds in Broad MagicWand\n"; return;}
    reset_selection();
    selection_is_on = true;
    conv_1d_3d();
   // int pix_diff;                  // pixel color diff from ref point (y,x)
    unsigned char r1,r2,g1,g2,b1,b2;
    r1 = pix[y][x][0];
    g1 = pix[y][x][1];
    b1 = pix[y][x][2];
    Lab p1 = RGB_to_Lab(r1, g1, b1);

    for(int i = 0 ; i < height ; ++i)
    {
        for(int j =0 ; j < width ; ++j)
        {
            r2 = pix[i][j][0];
            g2 = pix[i][j][1];
            b2 = pix[i][j][2];
            Lab p2 = RGB_to_Lab(r2, g2, b2);
          //  pix_diff=0;
          //  for(int k =0 ; k < 3 ; k++)
          //     { pix_diff = max(pix_diff,abs(pix[y][x][k]-pix[i][j][k])); }
          //  if(pix_diff <= tolerance)
          //      {pixel_is_selected[i][j] = 1;}
            double dL = p1.L - p2.L;
            double da = p1.a - p2.a;
            double db = p1.b - p2.b;

            double distance_squared = dL*dL + da*da + db*db;

            if (distance_squared <= tolerance * tolerance)
            {
                if( !pixel_is_selected[i][j] )
                {
                    selected_pixels++;
                    pixel_is_selected[i][j] = 1;
                    mask[i*width*channels + j*channels +3] = 100;
                }
                
            }
        }
    }

}

void image::rec_selection(int x1 , int y1 , int x2 , int y2)
{ 
    reset_selection();
    selection_is_on = true;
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
        if( !pixel_is_selected[i][j] )
        {
            selected_pixels++;
            pixel_is_selected[i][j] = 1;
            mask[i*width*channels + j*channels +3] = 100;
        } 
    }
   }
}

void image::circle_selection(int x0 , int y0 , int x1 , int y1)
    {
        reset_selection();
        selection_is_on = true;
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
                    {
                        if( !pixel_is_selected[i][j] )
                        {
                            selected_pixels++;
                            pixel_is_selected[i][j] = 1;
                            mask[i*width*channels + j*channels +3] = 100;
                        }
                    }
            }
        }
        return;
    }
void image::add_point(int x , int y)
{
    point p; p.x = x ; p.y = y; polygon.push_back(p); 
}

void image::clear_polygon() { polygon.clear(); selected_pixels = 0;}

void  image::polygon_selection()
{
    if( polygon.size() < 3 ) { cout<<"At least 3 non-straight Points needed !\n"; return ;}
    if( !isLine() ) {return;}
    reset_selection();
    selection_is_on = true;
    int x_max=0 , x_min=width-1 , y_min = height-1 , y_max = 0;
    vector<point> line;
    for(int i = 0 ; i < polygon.size() ; i++)
    {
        point p1 = polygon[i];
        point p2 = polygon[(i+1)%polygon.size()];
        x_max = max(x_max,p1.x);
        x_min = min(x_min,p1.x);
        y_max = max(y_max,p1.y);
        y_min = min(y_min,p1.y);
        draw_line( p1.x  ,p1.y , p2.x , p2.y);    
        line.clear();
    }
    x_max = min(x_max,width-1);
    x_min = max(x_min,0);
    y_max = min(y_max,height-1);
    y_min = max(y_min,0);
    fill_area(x_min,y_min,x_max,y_max);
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

    if( !pixel_is_selected[y1][x1])
    {
        pixel_is_selected[y1][x1] = 1;  //starting pixel is always true , so i made it true before making any modifications in axes
        mask[y1*width*channels + x1*channels + 3] = 100;
        selected_pixels++;
    }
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
        if( !pixel_is_selected[y1][x1] )
        {
            selected_pixels++;
            pixel_is_selected[y1][x1] = 1;
            mask[y1*width*channels + x1*channels +3] = 100;
        }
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
                     mask[i*width*channels + left*channels + 3] = 100;

                     pixel_is_selected[i][right--]=1;
                     mask[i*width*channels + right*channels + 3] = 100;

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

/*
void image::fill_area(int x_min , int y_min , int x_max , int y_max)
{
    queue<int> interval;
    for(int i = y_min ; i <= y_max ; i++)
    {
        int j ;
        for( j = x_min ; j <= x_max ; j++)
        {
            if(pixel_is_selected[i][j] && !pixel_is_selected[i][j+1])
            {
                
                for( int k = 0 ; k < boundry.size() ; k++)
                {
                    if( binary_search(boundry[k],point(j,i)) )
                        interval.push(j);
                }
            }
        }
        if(pixel_is_selected[i][j] && !pixel_is_selected[i][j-1])
        {
            for( int k = 0 ; k < boundry.size() ; k++)
            {
                if( binary_search( boundry[k],point(j,i)) )
                    interval.push(j);
            }
        }
        while( !interval.empty() )
        {
          int  start = - 1 , end = -1;
            start = interval.front();
            interval.pop();
            if( !interval.empty())
            {
                end = interval.front();
                interval.pop();
            }
            if( start>= 0 && end >= 0)
            {
                for(j = start ; j <= end ; j++)
                {
                    pixel_is_selected[i][j] = 1;
                    mask[i*width*channels + j*channels + 3] = 100;
                }
            }
        }
    }
}
*/

void image::fill_area(int x_min, int y_min, int x_max, int y_max)
{
    vector<double> intersections;

    for (int i = y_min; i <= y_max; i++)
    {
        intersections.clear();

        double scan_y = i + 0.5;

        // Find intersections with polygon edges
        for (int k = 0; k < polygon.size(); k++)
        {
            point p1 = polygon[k];
            point p2 = polygon[(k + 1) % polygon.size()];

            // Ignore horizontal edges and handle shared vertices
            if (p1.y == p2.y)
                continue;

            double ymin = min(p1.y, p2.y);
            double ymax = max(p1.y, p2.y);

            if (scan_y >= ymin && scan_y < ymax)
            {
                double x = p1.x +
                    (scan_y - p1.y) *
                    (p2.x - p1.x) /
                    (double)(p2.y - p1.y);

                intersections.push_back(x);
            }
        }

        // Sort intersections from left to right
        sort(intersections.begin(), intersections.end());

        // Fill between pairs
        for (int k = 0; k + 1 < intersections.size(); k += 2)
        {
            int start = ceil(intersections[k] - 0.5);
            int end   = floor(intersections[k + 1] - 0.5);

            start = max(start, x_min);
            end   = min(end, x_max);

            for (int j = start; j <= end; j++)
            {
                if( !pixel_is_selected[i][j] )
                {
                    selected_pixels++;
                    pixel_is_selected[i][j] = 1;
                    mask[i*width*channels + j*channels +3] = 100;
                }
            }
        }
    }
}

bool image::is_on_line(vector<point> line , point p)
{
    for(int i = 0 ; i < line.size() ; i++)
    {
        if( p.x == line[i].x && p.y == line[i].y) { return true;}
    }
    return false;
}

void image::Transparency(int tolerance)
{
   // if( !selection_is_on && !wand_is_on ) { cout<<"No Selection Applied\n"; return;}
   // store_state(Was_Filter);
   // conv_1d_3d();
    for(int i = 0 ; i < height ; i++)
     for(int j =0 ; j < width ; j++)
        if(pixel_is_selected[i][j])
            pix[i][j][3] = tolerance;        // not selected becomes totally Transparent
   //conv_to_1d();
}

void image::remove_selected()
{
    if( !selection_is_on && !wand_is_on ) { cout<<"No Selection Applied!\n"; return;}
    reverse_selection();
    Transparency(0); 
}

void image::hide_selection()
{
    if( !selection_is_on && !wand_is_on ) { cout<<"No Selection Applied!\n"; return;}
    for(int i = 0 ; i < height*width ; i++)
        mask[i*channels+3] = 0;
}
void image::show_selection()
{
    if( !selection_is_on && !wand_is_on ) { cout<<"No Selection Applied!\n"; return;}
    for(int i = 0 ; i < height ; i++)
        for(int j = 0 ; j < width ; j++)
            if(pixel_is_selected[i][j])
                mask[i*width*channels + j*channels + 3] = 100;
}
 

/////////////////////// Erase Selection ////////////////


void image::erase_rec(int x1 , int y1 , int x2 , int y2)
{ 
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
       if( pixel_is_selected[i][j] )
        {
            selected_pixels--;
            pixel_is_selected[i][j] = 0;
            mask[i*width*channels + j*channels +3] = 0;
        } 
    }
   }
   if( selected_pixels <= 0)
   {
       set_selection();
   }
}





