#ifndef pixel_h
#define pixel_h
#include <iostream>
using namespace std;
class Pixel{
private:
  int r;
  int g;
  int b;
public:
  Pixel();
  Pixel(int red,int green,int blue);

  int getR() const;
  int getG() const;
  int getB() const;

  void setR(int v);
  void setG(int v);
  void setB(int v);

  static int clamp(int v); 
  
  Pixel operator+(const Pixel& p) const;
  friend ostream& operator<<(ostream& out,const Pixel& p);
};
#endif
