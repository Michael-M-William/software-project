#include <iostream>
#include "helper.h"
using namespace std;
/*
    void help:: convert_to_1d(unsigned char *&y,unsigned char ***&x,int d1,int d2,int d3)
    {
        
    int i=0,j=0,k=0;
    for(i=0;i<d1;i++)
        for(j=0;j<d2;j++)
            for(k=0;k<d3;k++)
            { 
                y[k+(j*d3)+(i*d2*d3)]=x[i][j][k];//fill
    }
    }
    void help:: convert_to_3d(unsigned char ***&y,unsigned char *&x,int d1,int d2,int d3)
    {
    int i=0,j=0,k=0;
    for(i=0;i<d1;i++)
        for(j=0;j<d2;j++)
            for(k=0;k<d3;k++)
                y[i][j][k]=x[k+(j*d3)+(i*d2*d3)];//fill
    }
*/
template<typename E>
void help:: crt_3d_arr(E ***&x,int d1,int d2,int d3)
{
    if(x!=nullptr)
    {
        cout<<"there is alrady array; deleter it first";
        return;
    }
    int i=0,j=0,k=0;
    x=new E** [d1];
    for(i=0;i<d1;i++){
        x[i]=new E* [d2];
        for(j=0;j<d2;j++){
            x[i][j]=new E [d3];
        }
    }
}

template<typename E>
void help:: crt_2d_arr(E **&x,int d1,int d2)
{
    if(x!=nullptr)
    {
        cout<<"there is alrady array; deleter it first";
        return;
    }
    int i=0,j=0,k=0;
    x= new E* [d1];
    for(i=0;i<d1;i++){
        x[i]=new E [d2];
    }
}

/*
void help:: crt_3d_arr(unsigned char ***&x,int d1,int d2,int d3)

{
    if(x!=nullptr)
    {
        cout<<"there is alrady array; deleter it first";
        return;
    }
    int i=0,j=0,k=0;
    x=new unsigned char** [d1];
    for(i=0;i<d1;i++){
        x[i]=new unsigned char* [d2];
        for(j=0;j<d2;j++){
            x[i][j]=new unsigned char [d3];
        }
    }
}


void help:: crt_2d_arr(unsigned char **&x,int d1,int d2)
{
    if(x!=nullptr)
    {
        cout<<"there is alrady array; deleter it first";
        return;
    }
    int i=0,j=0,k=0;
    x= new unsigned char* [d1];
    for(i=0;i<d1;i++){
        x[i]=new unsigned char [d2];
    }
}

void help:: crt_3d_arr(bool ***&x,int d1,int d2,int d3)
{
    if(x!=nullptr)
    {
        cout<<"there is alrady array; deleter it first";
        return;
    }
    int i=0,j=0,k=0;
    x=new bool** [d1];
    for(i=0;i<d1;i++){
        x[i]=new bool* [d2];
        for(j=0;j<d2;j++){
            x[i][j]=new bool [d3];
        }
    }
}


void help:: crt_2d_arr(bool **&x,int d1,int d2)
{
    if(x!=nullptr)
    {
        cout<<"there is alrady array; deleter it first";
        return;
    }
    int i=0,j=0,k=0;
    x= new bool* [d1];
    for(i=0;i<d1;i++){
        x[i]=new bool [d2];
    }
}
*/

////delet

template<typename E>
void help:: delete_3d_arr(E ***&x,int d1,int d2,int d3)
{
    if(x==nullptr)
    {
        cout<<"there is no array";
        return;
    }

    int i=0,j=0,k=0;

    for(i=0;i<d1;i++){

        for(j=0;j<d2;j++){
            delete[]x[i][j];
        }
    delete[]x[i];
    }
    delete[]x;

}
template<typename E>
void help:: delete_2d_arr(E **&x,int d1,int d2)
{
     if(x==nullptr)
    {
        cout<<"there is no array";
        return;
    }
    int i=0,j=0,k=0;
    for(i=0;i<d1;i++){
        delete[]x[i];
    }
     delete[]x;
}

/*
void help:: delete_3d_arr(unsigned char ***&x,int d1,int d2,int d3)
{
    
     if(x==nullptr)
    {
        cout<<"there is no array";
        return;
    }

    int i=0,j=0,k=0;

    for(i=0;i<d1;i++){

        for(j=0;j<d2;j++){
            delete[]x[i][j];
        }
    delete[]x[i];
    }
    delete[]x;

}

void help:: delete_2d_arr(unsigned char **&x,int d1,int d2)
{
     if(x==nullptr)
    {
        cout<<"there is no array";
        return;
    }
    int i=0,j=0,k=0;
    for(i=0;i<d1;i++){
        delete[]x[i];
    }
     delete[]x;
}

void help:: delete_3d_arr(bool ***&x,int d1,int d2,int d3)
{
    if(x==nullptr)
    {
        cout<<"there is no array";
        return;
    }

    int i=0,j=0,k=0;

    for(i=0;i<d1;i++){

        for(j=0;j<d2;j++){
            delete[]x[i][j];
        }
    delete[]x[i];
    }
    delete[]x;

}

void help:: delete_2d_arr(bool **&x,int d1,int d2)
{
    if(x==nullptr)
    {
        cout<<"there is no array";
        return;
    }
    int i=0,j=0,k=0;
    for(i=0;i<d1;i++){
        delete[]x[i];
    }
     delete[]x;
}
void help:: print_3d(int **&x,int d1,int d2)
{

    if(x!=nullptr)
    {
        cout<<"there is alrady array; deleter it first";
        return;
    }

    int i=0,j=0;

    for(i=0;i<d1;i++){
        for(j=0;j<d2;j++)
        {
            cout<<x[i][j]<<"  ";
        }
        cout<<endl;
    }


}
int main(){
help a;
int ***x;
a.crt_3d_arr(x,5,5,5);
}
*/
