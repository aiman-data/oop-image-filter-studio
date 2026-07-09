#include "InvertFilter.h"
InvertFilter::InvertFilter() : Filter("Invert") {}
void InvertFilter::apply(Image& img){
    for(int i=0;i<img.getHeight();i++){
        for(int j=0;j<img.getWidth();j++){
            int r = img.at(i,j).getR();
            int g = img.at(i,j).getG();
            int b = img.at(i,j).getB();
            img.at(i,j).setR(255 - r);
            img.at(i,j).setG(255 - g);
            img.at(i,j).setB(255 - b);
        }
    }
}