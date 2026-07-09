#ifndef Image_h
#define Image_h
#include "pixel.h"
#include <iostream>
using namespace std;
class Image{
private:
  int width;
  int height;
  Pixel** grid;
public:
  Image(int w,int h);
  Image(const Image&);
  ~Image();
  Pixel& at(int r,int c);
  const Pixel& at(int r,int c) const;
  int getWidth() const;
  int getHeight() const;
  void displayASCII() const;      
};
#endif