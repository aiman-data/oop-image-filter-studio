#ifndef FlipVerticalFilter_h
#define FlipVerticalFilter_h
#include "Filter.h"
class FlipVerticalFilter : public Filter{
public:    
    FlipVerticalFilter();
    void apply(Image& img);
};
#endif