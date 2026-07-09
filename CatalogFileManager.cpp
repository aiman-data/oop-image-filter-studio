#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include "CatalogFileManager.h"
using namespace std;
int CatalogFileManager::splitLine(const char* line,char fields[][100],int maxFields)const {
            int fieldCount = 0;
            int charIndex = 0;
            for(int i=0;line[i] != '\0';i++){
                if(line[i] == '|'){
                    fields[fieldCount][charIndex] = '\0';
                    fieldCount++;
                    charIndex = 0;
                    if(fieldCount >= maxFields)  break;
                }
                    else{
                        fields[fieldCount][charIndex] = line[i];
                        charIndex++;

                    }
                }
                if(charIndex>0){
                    fields[fieldCount][charIndex] = '\0';
                    fieldCount++;                   
                }
                return fieldCount;
            }
CatalogFileManager::CatalogFileManager(const char* fn){
    strcpy(filename,fn);
    count = 0;
}
void CatalogFileManager::load(){
    ifstream file(filename);
    if(!file.is_open()){
        cout << "Could not open catalog file: " << filename << endl;
        return;
    }
    char line[150];
    while(file.getline(line,150)){
        if(count>=maxFilters) break;
            if(strlen(line) == 0)
                continue;
        char fields[4][100];
        int n = splitLine(line,fields,4);
        if(n<4)  continue;
        catalog[count].id = atoi(fields[0]);
        strcpy(catalog[count].name,fields[1]);
        strcpy(catalog[count].catagory,fields[2]);
        catalog[count].enabled = (fields[3][0] == '1');
        count++;
        }
        file.close();
        cout << "Filters loaded from catalog"<<endl;
    }
void CatalogFileManager::save(){
    ofstream file(filename);
    if(!file.is_open()){
        cout << "Error: cannot save to " << filename << endl;
        return;
    }
    for(int i=0;i<count;i++){
        file << catalog[i].id << "|" << catalog[i].name << "|" << catalog[i].catagory << "|"
         << (catalog[i].enabled ? "1" : "0") << endl;
    }
    file.close();
    cout << "Catalog saved " << endl;
}
void CatalogFileManager::toggle(int id){
    for(int i=0;i<count;i++){
        if(catalog[i].id == id){
            catalog[i].enabled = !catalog[i].enabled;
            cout << catalog[i].name << "is now " << (catalog[i].enabled ? "Enabled" : "Disabled")<<endl;
            save();
            return;
        }
    }
    cout << "Filter id " << id << " not found " << endl;

}
void CatalogFileManager::displaycatalog() const {
    cout << endl;
    cout << "======== Filter Catalog ========" << endl;
    cout << "--------------------------------" << endl;
    cout << "ID      | Name      | status " << endl;
    cout << "--------------------------------" << endl;
    for(int i=0;i<count;i++){
        if(catalog[i].id < 10)
          cout << "0" << catalog[i].id;
        else 
          cout << " " << catalog[i].id; 
        cout << " | " << catalog[i].name; 
        int len = strlen(catalog[i].name);
        for(int s = len;s<17;s++)
          cout << " " ;
        cout << "|" << (catalog[i].enabled ? "Enabled" : "Disabled") << endl;  
    }
    cout << "--------------------------------" << endl;
}
bool CatalogFileManager::isEnabled(int id) const{
    for(int i=0;i<count;i++){
        if(catalog[i].id == id){
            return catalog[i].enabled;
        }
    }
    return false;     //if not fount , treat as disabled 
}
int CatalogFileManager::getCount() const{
    return count;
}



