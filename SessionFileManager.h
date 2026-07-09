#ifndef SessionFileManager_h
#define SessionFileManager_h
class SessionFileManager{
    char filename[50];
    
public:
  int splitLine(const char* line,char fields[][200],int maxFields) const;
  void append(const char* cnic,const char* timestamp,const char* filterUsed,const char* outputFile);
  SessionFileManager(const char* filename);
  void loadForCNIC(const char* cnic) const;
  void displayAll() const;
};
#endif