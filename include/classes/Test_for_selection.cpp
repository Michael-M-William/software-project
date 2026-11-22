/*#include <iostream>
using namespace std;
class selection{

    bool ** pixel_is_selected;
    int ** image ;

    int height ;
    int width ;
public:
    selection(int h , int w) : height(h) , width(w) 
    {
        image = new int * [h];
        pixel_is_selected = new bool * [h];
        for(int i = 0 ; i < h; i++)
            { image[i] = new int[w]; pixel_is_selected[i] = new bool[w]; }
        for(int i = 0 ; i < height ; i ++)
        {
           // cout<<"Row "<<i+1<<" : ";
            for(int j =0 ; j < width ; j++)
                image[i][j] = (2 * i * j)%10;
        }
    }
    ~selection()
    {
        for(int i = 0 ; i < width ; i++)
        { delete image[i]; pixel_is_selected[i]; }
        delete[] image;
        delete[] pixel_is_selected;
    }

    void reset_selection()
    {  
        for(int i = 0 ; i < height ; i++)
        {  
            for(int j = 0 ; j < width ; j++)
            {pixel_is_selected[i][j] = 0 ;}
        }    
        return;     
    }

    void set_selection()
    {  
        for(int i = 0 ; i < height ; i++)
        {  
            for(int j = 0 ; j < width ; j++)
            {pixel_is_selected[i][j] = 1 ;}
        }    
        return;     
    }

    void select_rectangular(int x1 , int y1 , int x2 , int y2)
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

    void circle(int h , int k , int x1 , int y1)
{
    reset_selection();

    int radius = floor( sqrt( (x1-h)*(x1-h) + (y1-k)*(y1-k) ) );
    int x = 0 , y = radius  , p = 1 - radius ;
    
        while( y >= x)
        {
            if( p < 0)
            {
                p = p + 2*x + 3 ;
                x++;
            }
            else
            {
                p = p + 2*x - 2*y + 5 ;
                x++; y--;
            }

            // check boudries first , don't forget !!!!!!
            pixel_is_selected[min(height-1,k+y)][min(width-1,h+x)] = 1;
            pixel_is_selected[min(height-1,k+y)][max(0,h-x)] = 1;
            pixel_is_selected[max(0,k-y)][min(width-1,h+x)] = 1;
            pixel_is_selected[max(0,k-y)][max(0,h-x)] = 1;
            pixel_is_selected[min(height-1,k+y)][min(width-1,h+x)] = 1;
            pixel_is_selected[min(height-1,k+y)][max(0,h-x)] = 1;
            pixel_is_selected[max(0,k-y)][min(width-1,h+x)] = 1;
            pixel_is_selected[max(0,k-y)][max(0,h-x)] = 1;
        }

       // pixel_is_selected[min(height-1,h+radius)][k] = 1;
       // pixel_is_selected[max(0,h-radius)][k] = 1;
        pixel_is_selected[h][max(0,k-radius)] = 1;
        pixel_is_selected[h][min(width-1,k+radius)] = 1;

        int i = max(k-radius , 0); 
        int x_min = max(h-radius , 0); 
        int y_limit = min(k + radius +1 , width) ;
        int x_limit = min(h + radius +1 , height) ;
        bool can_set = 0 ;
       /* for(; i < y_limit ; i++)
        {
            can_set = 0 ;
            for(int j = x_min; j < x_limit ; j++)
            {
                if(pixel_is_selected[i][j] && j+1 < x_limit )
                {
                    if( !pixel_is_selected[i][j+1])
                        {can_set = !can_set; j++;}
                }
                if(can_set)
                {
                   // if( !pixel_is_selected[i][j] )
                   // {
                        pixel_is_selected[i][j] = 1;
                   // }
                }
            }
        } 
        
    return ;   
}
    void circle_selection(int x0 , int y0 , int x1 , int y1)
    {
        reset_selection();

        int r_squared = (x0-x1)*(x0-x1) + (y0-y1)*(y0-y1) ;
        int r = floor(sqrt(r_squared));
        int x_min = max(0,x0-r);  //j
        int i = max(0,y0-r);
        int y_max = min(height,y0+r+1);
        int x_max = min(width,x0+r+1);

        for(; i < y_max ; i++)
        {
            for(int j = x_min ; j < x_max ; j++ )
            {
                int d = (j-x0)*(j-x0) + (i-y0)*(i-y0) ;
                if( d <= r_squared )
                    {pixel_is_selected[i][j] = 1 ;}
            }
        }
        return;
    }

    void display()
    {
        for(int i = 0 ; i < height ; i ++)
        {
            for(int j = 0 ; j < width ; j++)
            {
                cout<<image[i][j]<<" ";
            }
            cout<<"  |   ";
            for(int j = 0 ; j < width ; j++)
            {
                cout<<pixel_is_selected[i][j]<<" ";
            }
            cout<<endl;
        }
        
    }

};

int main()
{
    selection ss(20,20);
    ss.select_rectangular(-1,-1 , 22 , 22);
   // ss.circle_selection( 0, 0 , 1 ,10);         // 10 10 1 10
    ss.display();
    cout<<endl;
   // ss.my_circle( 10 , 10 , 0 ,10);
   // ss.display();
    return 0;
}
    */