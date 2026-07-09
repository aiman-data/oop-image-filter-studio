#include "Filter.h"
#ifndef RedChannelFilter_h
#define RedChannelFilter_h
class RedChannelFilter : public Filter{
public:
  RedChannelFilter();
  void apply(Image& img);    
};
#endif