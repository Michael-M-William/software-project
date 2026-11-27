#pragma once

class help
{
//interface:
public:
//crt_3d_arr
//crt_2d_arr
//delete_3d_arr
//delete_2d_arr

    template<typename E>
    void crt_3d_arr(E ***&x,int d1,int d2,int d3);

    template<typename E>
    void crt_2d_arr(E **&x,int d1,int d2);
    
   template<typename E>
    void delete_3d_arr(E ***&x,int d1,int d2,int d3);

   template<typename E>
    void delete_2d_arr(E **&x,int d1,int d2);
    

    //void convert_to_1d(unsigned char *&y,unsigned char ***&x,int d1,int d2,int d3);
    //void convert_to_3d(unsigned char ***&y,unsigned char *&x,int d1,int d2,int d3);

    void print_3d(int **&x,int d1,int d2);
    

};
