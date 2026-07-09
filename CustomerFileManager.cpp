#include <iostream>
#include <fstream>
#include <cstring>
#include "CustomerFileManager.h"
using namespace std;
int CustomerFileManager::splitLine(const char* line,char fields[][150],int maxFields) const{
    int fieldCount = 0;
    int charIndex = 0;
    for(int i=0; line[i] != '\0'; ++i){
        if (line[i] == '|'){
            fields[fieldCount][charIndex] = '\0';
            fieldCount++;
            charIndex = 0;
            if(fieldCount >= maxFields) break;
        } else {
            if(charIndex < 149) fields[fieldCount][charIndex++] = line[i];
        }
    }
    if(charIndex > 0 && fieldCount < maxFields){
        fields[fieldCount][charIndex] = '\0';
        fieldCount++;
    }
    return fieldCount;
}
CustomerFileManager::CustomerFileManager(const char* fn,const char*bf){
    strncpy(filename, fn, sizeof(filename)-1);
    filename[sizeof(filename)-1] = '\0';
    strncpy(blockedFile, bf, sizeof(blockedFile)-1);
    blockedFile[sizeof(blockedFile)-1] = '\0';
    count = 0;
    for(int i=0;i<maxCustomers;i++){
        customers[i] = nullptr;
    }
    cout << "CustomerFileManager ready" << endl;
}
CustomerFileManager::~CustomerFileManager(){
    for(int i=0;i<count;i++){
        delete customers[i];
        customers[i] = nullptr;
    }
}
void CustomerFileManager::loadAll(){
    for(int i=0;i<count;i++){
        delete customers[i];
        customers[i] = nullptr;
    }
    count = 0;
    ifstream file(filename);
    if(!file.is_open()){
        cout << "Customers.txt not found " << endl;
        return;
    }
    char line[400];
    while(file.getline(line,400)){
        if(strlen(line) == 0) continue;
        char fields[7][150];
        int n = splitLine(line,fields,7);
        if(n < 7) continue;
        Customer* c = new Customer(fields[0],fields[1],fields[2],fields[4],fields[3],fields[5][0]);
        c->setIsBlocked(fields[6][0] == '1');
        customers[count] = c;
        count++;
        if(count >= maxCustomers) break;
    }
    file.close();
    cout << count << "Customers loaded." << endl;
}
//saving all
void CustomerFileManager::saveAll(){
    ofstream file(filename);
    if(!file.is_open()){
        cout << "Error: cannot save customers.txt"<< endl;
        return;
    }
    for(int i=0;i<count;i++){
        Customer* c = customers[i];
        file << c->getCNIC() << "|" << c->getPassword() << "|" << c->getName() << "|" << c->getPhone() << "|"
             << c->getCity() << "|" << c->getGender() << "|" << (c->getIsBlocked() ? "1" : "0") << endl;
    }
    file.close();

}
//Checking whether the CNIC is blocked 
bool CustomerFileManager::isCnicBlocked(const char* cnic) const{
    ifstream file(blockedFile);
    if(!file.is_open()) return false;
    char line[128];
    while(file.getline(line, sizeof(line))){
        if(strcmp(line, cnic) == 0){
            return true;
        }
    }
    return false;
}
//Adding customer 
bool CustomerFileManager::addCustomer(Customer* c){
    if(searchbyCNIC(c->getCNIC()) != nullptr){
        cout << "Error cnic already registered" << endl;
        return false;
    }
    if(isCnicBlocked(c->getCNIC())){
        cout << "Error: This Cnic is blocked" << endl;
        return false;
    }
    if(count >= maxCustomers){
        cout << "Error: Customers list full" << endl;
        return false;
    }
    customers[count] = c;
    count++;
    saveAll();
    cout << "Registration successful!" << endl;
    return true;
}
//searching by CNIC
Customer* CustomerFileManager::searchbyCNIC(const char* cnic) const{
    for(int i=0;i<count;i++){
        if(strcmp(customers[i]->getCNIC(),cnic) == 0)
         return customers[i];
    }
    return nullptr;
}
//searching by Name
Customer* CustomerFileManager::searchbyName(const char* name) const{
    for(int i=0;i<count;i++){
        if(strcmp(customers[i]->getName(),name) == 0)
         return customers[i];
    }
    return nullptr;
}
//Block
void CustomerFileManager::block(const char* cnic){
    Customer* c = searchbyCNIC(cnic);
    if(c==nullptr){
        cout << "Customer not found" << endl;
        return;
    }
    c->setIsBlocked(true);
    saveAll();
    ofstream bf(blockedFile,ios::app);
    if(bf.is_open()){
        bf << cnic << endl;
        bf.close();
    }
    cout << "Customer " << cnic << " Blocked" << endl;
}
//delete record
void CustomerFileManager::deleteRecord(const char* cnic){
    int foundIndex = -1;
    for(int i=0;i<count;i++){
        if(strcmp(customers[i]->getCNIC(),cnic) == 0){
          foundIndex = i;
          break;
        }
    }
    if(foundIndex == -1){
        cout << "Customer not found " << endl;
        return;
    }
    delete customers[foundIndex];
    for(int i=foundIndex;i<count-1;i++){
        customers[i] = customers[i+1];
    }
    customers[count-1] = nullptr;
    count--;
    saveAll();
    cout << "customer deleted" << endl;
}
//displays all
void CustomerFileManager::displayAll() const{
    if(count==0){
        cout << "No customers registered" << endl;
        return;
    }
    cout << endl;
    cout << "==========All Customers==========" << endl;
    cout << "----------------------------------" << endl;
    cout << "CNIC         | Name      | Blocked" << endl;
    cout << "----------------------------------" << endl;
    for(int i=0;i<count;i++){
        Customer* c = customers[i];
        cout << c->getCNIC() << " | " << c->getName() << " | "
             << (c->getIsBlocked() ? "Blocked" : "Active") << endl;
    }
    cout << "------------------------------------" << endl;
}
//getting count
int CustomerFileManager::getCount() const{
    return count;
}





 





   
