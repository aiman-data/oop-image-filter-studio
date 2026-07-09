#ifndef ImageFileManager_h
#define ImageFileManager_h
#include "Image.h"
class ImageFileManager{
public:
  static bool loadImage(const char* path,Image*& img);
  static bool saveImage(const char* path,const Image& img);    
};
#endif