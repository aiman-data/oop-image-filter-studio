#include "ContrastFilter.h"
ContrastFilter::ContrastFilter() : Filter("Contrast") {}
void ContrastFilter::apply(Image& img){
    int maxValue = 255;
    int minValue = 0;
    for(int i=0;i<img.getHeight();i++){
        for(int j=0;j<img.getWidth();j++){
            int r = img.at(i,j).getR();
            int g = img.at(i,j).getG();
            int b = img.at(i,j).getB();
             if(r<minValue)
              minValue = r;
             if(r>maxValue)
               maxValue = r;
             if(g<minValue)
              minValue = g;
             if(g>maxValue)
               maxValue = g; 
             if(b<minValue)
              minValue = b;
             if(b>maxValue)
               maxValue = b;         
        }
    }
    if(maxValue == minValue)
     return;   //to avoid division by zero
    for(int i=0;i<img.getHeight();i++){
        for(int j=0;j<img.getWidth();j++){
            int r = img.at(i,j).getR();
            int g = img.at(i,j).getG();
            int b = img.at(i,j).getB();
            int newR = (r-minValue)*255 / (maxValue-minValue);
            int newG = (g-minValue)*255 / (maxValue-minValue);
            int newB = (b-minValue)*255 / (maxValue-minValue);
            img.at(i,j).setR(newR);
            img.at(i,j).setG(newG);
            img.at(i,j).setB(newB);  
        }
    } 
}