#pragma once
using namespace std;

class layers
{
    private:
    int Img_num;
    int sl;//sellected layer
    unsigned char **img;
    public:
    void Transparency();//slider
    void Full_transcparency();
    void Add_layer();
    void Delete_layer();
    void Delete_alllayers();
    void Swap_layers(int i ,int j);
    void Go_up(int i);//swap
    void Go_down(int i);//swap
};