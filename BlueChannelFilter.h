#include "Filter.h"
#ifndef BlueChannelFilter_h
#define BlueChannelFilter_h
class BlueChannelFilter : public Filter{
public:
  BlueChannelFilter();
  void apply(Image& img);    
};
#endif