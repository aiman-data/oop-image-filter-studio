#include "pixel.h"
Pixel::Pixel(){
    r = 0;
    b = 0;
    g = 0;
}
Pixel::Pixel(int red,int green,int blue){
    r = clamp(red);
    g = clamp(green);
    b = clamp(blue);
}
int Pixel::getR() const{
    return r;
}
int Pixel::getB() const{
    return b;
}
int Pixel::getG() const{
    return g;
}
void Pixel::setR(int v){
   r = clamp(v);
}
void Pixel::setB(int v){
   b = clamp(v);
}
void Pixel::setG(int v){
   g = clamp(v);
}
int Pixel::clamp(int v){
    if(v<0)
     return 0;
    if(v>255)
     return 255;
    return v;  
}
Pixel Pixel::operator+(const Pixel& p) const{
    return Pixel(r+p.r,g+p.g,b+p.b);
}
ostream& operator<<(ostream& out,const Pixel& p){
    out<<" R= "<<p.r<<" G= "<<p.g<<" B= "<<p.b;
    return out;
}
