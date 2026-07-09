#include "FilterSession.h"
#include <iostream>
using namespace std;
FilterSession::FilterSession(){}
FilterSession::~FilterSession(){
    pipeline.clear();
}
FilterSession& FilterSession::addFilter(Filter* f){
    if(f==nullptr){
        cout << "Cannot add null filter" << endl;
        return *this;
    }
    if(!f->isEnabled()){
        cout << f->getName() << " is disabled. Can't add to pipeline." << endl;
        return *this;

    }
    pipeline.push_back(f);
    cout << "Added :" << f->getName() << endl;
    return *this;   // this enables method chaining   
}
void FilterSession::applyAll(Image& img){
    if(pipeline.size() == 0){
        cout << "Pipeline is empty> Add filters first." << endl;
        return;
    }
    cout << "======Applying Pipeline======" << endl;
    for(int i=0;i<(int)pipeline.size();i++){
        cout << endl;
        cout << "Appling Filter" << (i+1) << "/" << pipeline.size() << ": " << pipeline[i]->getName() << " ....";
        cout << endl;
        pipeline[i]->apply(img);
        img.displayASCII();
    }
        cout << endl;
        cout << pipeline.size() << " Filters applied " << endl;
}
void FilterSession::ShowPipeline() const {
    if(pipeline.size() == 0) {
        cout << "Pipeline empty" << endl;
        return;
    }
    cout << "Pipeline: [";
    for(int i=0;i<(int)pipeline.size();i++){
        cout << pipeline[i]->getName();
        if(i != (int)pipeline.size() - 1)
          cout << "-> ";
    }
    cout << " ] " << endl;
}
void FilterSession::clear(){
    pipeline.clear();
    cout << "Pipeline cleared " << endl;
}
int FilterSession::getCount() const{
    return (int)pipeline.size();
}


    


