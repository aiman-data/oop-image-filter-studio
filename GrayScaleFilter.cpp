#include "GrayScaleFilter.h"
GrayScaleFilter::GrayScaleFilter() : Filter("Grayscale"){}
void GrayScaleFilter::apply(Image& img){
    for(int i=0;i<img.getHeight();i++){
        for(int j=0;j<img.getWidth();j++){
            int r = img.at(i,j).getR();
            int g = img.at(i,j).getG();
            int b = img.at(i,j).getB();
            int average = (r+b+g) / 3;
            img.at(i,j).setR(average);
            img.at(i,j).setG(average);
            img.at(i,j).setB(average);
        }
    }
}