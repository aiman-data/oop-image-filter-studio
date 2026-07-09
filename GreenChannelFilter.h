#include "Filter.h"
#ifndef GreenChannelFilter_h
#define GreenChannelFilter_h
class GreenChannelFilter : public Filter{
public:
  GreenChannelFilter();
  void apply(Image& img);    
};
#endif