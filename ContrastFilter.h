#include "Filter.h"
#ifndef ContrastFilter_h
#define ContrastFilter_h
class ContrastFilter : public Filter{
public:
   ContrastFilter();
   void apply(Image& img);
};
#endif