#include "Filter.h"
#include <cstring>
Filter::Filter(const char* n){
    name = new char[strlen(n) + 1];
    strcpy(name,n);
    enabled = true;  //by default all filters enabled
}
Filter::~Filter(){
    delete[] name;
    name = nullptr;
}
const char* Filter::getName() const{
    return name;
}
bool Filter::isEnabled() const{
    return enabled;
}
void Filter::setEnabled(bool v){
     enabled = v;
}