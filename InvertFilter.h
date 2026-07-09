#ifndef InvertFilter_h
#define InvertFilter_h
#include "Filter.h"
class InvertFilter : public Filter{
public:
   InvertFilter();
   void apply(Image& img);
};
#endif