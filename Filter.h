#ifndef Filter_h
#define Filter_h
#include "Image.h"
#include <iostream>
using namespace std;
class Filter{
protected:
  char* name;
  bool enabled;
public:
  Filter(const char* name);
  virtual ~Filter();
  virtual void apply(Image& img) = 0;
  const char* getName() const;
  bool isEnabled() const;
  void setEnabled(bool v);
};
#endif