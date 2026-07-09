#ifndef FilterSession_h
#define FilterSession_h
#include "Image.h"
#include "Filter.h"
#include <vector>
class FilterSession{
  std::vector<Filter*> pipeline;
public:
  FilterSession();
  ~FilterSession();
  FilterSession& addFilter(Filter* f);
  void applyAll(Image& img); 
  void ShowPipeline() const;
  void clear();
  int getCount() const;
};
#endif