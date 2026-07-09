#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include "ImageFileManager.h"
#include <iostream>
using namespace std;
bool ImageFileManager::loadImage(const char* path,Image*& img){
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* data = stbi_load(path,&width,&height,&channels,3);
    if(data == nullptr){
        cout << "Error could not load image " << path << endl;
        cout << "Make sure that the filre esits and is a valid file"<< endl;
        return false;
    }
    if(img != nullptr){
        delete img;
        img = nullptr;
    }
    img = new Image(width,height);
    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            int index = (i*width + j)*3;
            int r = (int)data[index+0];
            int g = (int)data[index+1];
            int b = (int)data[index+2];
            img->at(i,j) = Pixel(r,g,b);
        }
    }
    stbi_image_free(data);
    cout <<"Image successfully loaded!" << endl;
    cout <<"Size: " << width << " x " <<height << " pixels" << endl;
    cout << "Total Pixels : " <<(width*height)<<endl;
    return true;
}
bool ImageFileManager::saveImage(const char* path,const Image& img){
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = 3; 
    unsigned char* data = new unsigned char[width*height*channels];
    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            int index = (i*width + j)*3;
            data[index+0] = (unsigned char)img.at(i,j).getR();
            data[index+1] = (unsigned char)img.at(i,j).getG();
            data[index+2] = (unsigned char)img.at(i,j).getB();
        }
    }
    int result = stbi_write_png(path,width,height,channels,data,width*channels);
    delete[] data;
    data = nullptr;
    if(result==0){
        cout <<"Error: could not save image " << path<< endl;
        return false;
    }
    cout << "image saved successfully" <<endl;
    cout << "File: " << path << endl;
    cout << "Open in image viewer to see result" << endl;
    return true;
}












