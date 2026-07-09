#include "Image.h"
Image::Image(int w,int h){
    width = w;
    height = h;
    grid = new Pixel*[height];
    for(int i=0;i<height;i++){
        grid[i] = new Pixel[width];
    }
}
Image::Image(const Image& a){
    width = a.width;
    height = a.height;
    grid = new Pixel*[height];
    for(int i=0;i<height;i++){
        grid[i] = new Pixel[width];
        for(int j=0;j<width;j++){
            grid[i][j] = a.grid[i][j];
        }
    }
}
Image::~Image(){
    for(int i=0;i<height;i++){
        delete[] grid[i];
    }
    delete[] grid;
    grid = nullptr;
}
const Pixel& Image::at(int r,int c) const{
    return grid[r][c];
}

Pixel& Image::at(int r,int c){
    return grid[r][c];
}
int Image::getWidth() const{
    return width;
}
int Image::getHeight() const{
    return height;
}
void Image::displayASCII() const{
    const char* chars = " .:=-+*#@";
    int displayW = 50;
    int displayH = 20;
    int stepW = width/displayW;
    int stepH = height/displayH;
    if(stepW < 1)  stepW = 1;
    if(stepH < 1)  stepH = 1;
    cout << "Image Preview "<<width<<" x "<<height<<endl;
    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            int r = grid[i][j].getR();
            int b = grid[i][j].getB();
            int g = grid[i][j].getG();
            int brightness = (r+b+g)/3;   //average of r,b and g
            int index = brightness*8 /255;
            cout << chars[index];
        }
        cout << endl;
    }
}

