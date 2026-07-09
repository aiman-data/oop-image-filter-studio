#include "SessionFileManager.h"
#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;
int SessionFileManager::splitLine(const char* line,char fields[][200],int maxFields) const{
    int fieldCount = 0;
    int charIndex = 0;
    for(int i=0;line[i] != '\0';i++){
        if (line[i] == '|'){
            fields[fieldCount][charIndex] = '\0';
            fieldCount++;
            charIndex = 0;
            if(fieldCount >= maxFields) 
             break;
    }
    else{
        fields[fieldCount][charIndex] = line[i];
        charIndex++;
    }
  }
  if(charIndex > 0){
    fields[fieldCount][charIndex] = '\0';
    fieldCount++;
  }
  return fieldCount;
}
SessionFileManager::SessionFileManager(const char* fn){
    strcpy(filename,fn);
    cout << "SessionFileManager ready " << endl;
}
void SessionFileManager::append(const char* cnic,const char* timestamp,const char* filterUsed,const char* outputFile)
{
    ofstream file(filename,ios::app);
    if(!file.is_open()){
        cout << "Error: cannot open sessions.txt" << endl;
        return;
    }
    file << cnic << "|" << timestamp << "|" << filterUsed << "|" << outputFile << endl;
    file.close();
    cout << "Session successfully recorded" << endl;
}
void SessionFileManager::loadForCNIC(const char* cnic) const{
    ifstream file(filename);
    if(!file.is_open()){
        cout << "No session history found " << endl;
        return;
    }
    cout <<endl;
    cout <<"======Your session history======" << endl;
    cout << "-------------------------------" << endl;
    char line[500];
    bool found = false;
    int sessionNum = 1;
    while(file.getline(line,500)){
        if(strlen(line) == 0)  
          continue;
          char fields[4][200];
          int n = splitLine(line,fields,4);
          if(n<4)  continue;
          if(strcmp(fields[0],cnic) == 0){
            cout << "Session "<< sessionNum << ":" << endl;
            cout << "date/Time : " << fields[1] << endl;
            cout << "Filters Used : " << fields[2] << endl;
            cout << "output file : " << fields[3] << endl;
            cout << "-------------------------------" << endl;
            found = true;
            sessionNum++;
          }
    }
    if(!found) {
        cout << "No sessions found for your account " << endl;
        cout << "-------------------------------" << endl;
    }
    file.close();
}
void SessionFileManager::displayAll() const{
    ifstream file(filename);
    if(!file.is_open()){
        cout << "No sessions recorded yet. " << endl;
        return;
    }
    cout << endl;
    cout <<"=======All sessions=======" << endl;
    cout << "-------------------------" << endl;
    char line[500];
    bool found = false;
    int total = 0;
    while(file.getline(line,500)){
        if(strlen(line) == 0)  
          continue;
          char fields[4][200];
          int n = splitLine(line,fields,4);
          if(n<4)  continue;
          total++;
          cout << "Sessions "<< total << ":" << endl;
          cout << "date/Time : " << fields[1] << endl;
          cout << "Filters Used : " << fields[2] << endl;
          cout << "output file : " << fields[3] << endl;
          cout << "-------------------------------" << endl;
          found = true;

    }
    if(!found){
        cout << "No sessions frecorded yet " << endl;
        cout << "-------------------------------" << endl;
    }
    else{
        cout << "Total sessions: " << total << endl;
    }
    file.close();
}
















