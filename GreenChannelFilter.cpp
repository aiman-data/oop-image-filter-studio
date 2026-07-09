#include "GreenChannelFilter.h"
GreenChannelFilter::GreenChannelFilter() : Filter("Green Channel"){}
void GreenChannelFilter::apply(Image& img){
    for(int i=0;i<img.getHeight();i++){
        for(int j=0;j<img.getWidth();j++){
            img.at(i,j).setR(0);
            img.at(i,j).setB(0);   // keeping green and setting other 2, = 0
        }
    }
}