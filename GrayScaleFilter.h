#ifndef GrayScaleFilter_h
#define GrayScaleFilter_h
#include "Filter.h"
class GrayScaleFilter : public Filter{
public:
  GrayScaleFilter();
  void apply(Image& img);
      
};
#endif