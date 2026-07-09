#ifndef BrightnessFilter_h
#define BrightnessFilter_h
#include "Filter.h"
class BrightnessFilter : public Filter{
private:
    int amount;    
public:    
    BrightnessFilter(int amount);
    void apply(Image& img);
    void setAmount(int v);
};
#endif