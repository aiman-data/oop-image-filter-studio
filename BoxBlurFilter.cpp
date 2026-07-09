#include "BoxBlurFilter.h"
BoxBlurFilter::BoxBlurFilter() : Filter("Box Blur"){}
void BoxBlurFilter::apply(Image& img){
    int height = img.getHeight();
    int width = img.getWidth();
    Image temp(width,height);
    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            int sumR = 0;
            int sumG = 0;
            int sumB = 0;
            int count = 0;
            for(int k=i-1;k<=i+1;k++){
                for(int c=j-1;c<=j+1;c++){
                    if(k>=0 && k<height && c>=0 && c<width){
                        sumR += img.at(k,c).getR();
                        sumG += img.at(k,c).getG();
                        sumB += img.at(k,c).getB();
                        count++;
                    }
                }
            }
          temp.at(i,j).setR(sumR/count);
          temp.at(i,j).setG(sumG/count);
          temp.at(i,j).setB(sumB/count);  
        }
    }
       for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            img.at(i,j) = temp.at(i,j);
        }
     }
}