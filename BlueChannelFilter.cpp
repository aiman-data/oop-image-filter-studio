#include "BlueChannelFilter.h"
BlueChannelFilter::BlueChannelFilter() : Filter("Blue Channel"){}
void BlueChannelFilter::apply(Image& img){
    for(int i=0;i<img.getHeight();i++){
        for(int j=0;j<img.getWidth();j++){
            img.at(i,j).setG(0);
            img.at(i,j).setR(0);   // keeping blue and setting other 2, = 0
        }
    }
}