#include "RedChannelFilter.h"
RedChannelFilter::RedChannelFilter() : Filter("Red Channel"){}
void RedChannelFilter::apply(Image& img){
    for(int i=0;i<img.getHeight();i++){
        for(int j=0;j<img.getWidth();j++){
            img.at(i,j).setG(0);
            img.at(i,j).setB(0);   // keeping red and setting other 2, = 0
        }
    }
}