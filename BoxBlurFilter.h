#ifndef BoxBlurFilter_h
#define BoxBlurFilter_h
#include "Filter.h"
class BoxBlurFilter : public Filter{
public:    
    BoxBlurFilter();
    void apply(Image& img);
};
#endif