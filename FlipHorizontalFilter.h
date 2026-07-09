#ifndef FlipHorizontalFilter_h
#define FlipHorizontalFilter_h
#include "Filter.h"
class FlipHorizontalFilter : public Filter{
public:    
    FlipHorizontalFilter();
    void apply(Image& img);
};
#endif