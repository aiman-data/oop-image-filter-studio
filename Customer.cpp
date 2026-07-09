#include <iostream>
#include <cstring>
#include "Customer.h"
using namespace std;
Customer::Customer() : User("",""){
    name = new char[1];
    city = new char[1];
    phone = new char[1];
    name[0] = '\0';
    city[0] = '\0';
    phone[0] = '\0';
    gender = ' ';
    sessionCount = 0;
    isBlocked = false;
}
Customer::Customer(const char* c,const char* p,const char* n,const char*ph,const char* ct,char g) : User(c,p){
    name = new char[strlen(n)+1];
    city = new char[strlen(ct)+1];
    phone = new char[strlen(ph)+1];
    strcpy(name,n);
    strcpy(city,ct);
    strcpy(phone,ph);
    gender = g;
    sessionCount = 0;
    isBlocked = false;
    cout << "Customer account created for :"<< name << endl;
}
Customer::~Customer(){
    delete[] name;
    delete[] phone;
    delete[] city;
    name = nullptr;
    phone = nullptr;
    city = nullptr;
}
bool Customer::login(){
    char enteredCNIC[20];
    char enteredPassword[20];
    int attempts = 0;
    cout <<"======Customer login======"<< endl;
    while(attempts<3){
        cout <<"Enter CNIC :" << endl;
        cin >> enteredCNIC;
        cout <<"Enter password:" <<endl;
        cin >> enteredPassword;
        if(strcmp(enteredCNIC,cnic) == 0 && strcmp(enteredPassword,password) == 0){
            if(isBlocked){
                cout <<"Your account is blocked. Kindly contact admin"<<endl;
                return false;
            }
            cout << "login successful. Welcome " << name << endl;
            return true;
        }
        attempts++;
        cout << "Wrong credentials attempt " << attempts <<"/3" << endl;
    }
    cout << "Too many failed attempts. Returning to main menu "<< endl;
    return false;
}
void Customer::showmenu(){
    cout << endl;
    cout << "---------------------------------------------" << endl;
    cout << "Welcome " << name <<endl;
    cout << "Number of sessions completed =" << sessionCount << endl;
    cout << "---------------------------------------------" << endl;
    cout << " 1. Browse Filter Catalog      " << endl;
    cout << " 2. Load Image                 " << endl;
    cout << " 3. Build Filter Pipeline      " << endl;
    cout << " 4. Apply Pipeline & Save      " << endl;
    cout << " 5. View My Session History    " << endl;
    cout << " 6. Logout                     " << endl;
    cout << "---------------------------------------------" << endl;
    cout <<"Your Choice: " << endl;
}
void Customer::loadImage(const char* path){
    cout << "Loading image from " << path << endl;
}
void Customer::buildPipeline(){
    cout << "Building pilpeline " << endl;
}
void Customer::viewHistory(){
    cout << "Viewing history " << endl;  
}
bool Customer::getIsBlocked() const{
    return isBlocked;
}
const char* Customer::getName() const{
    return name;
}
const char* Customer::getPhone() const{
    return phone;
}
const char* Customer::getCity() const{
    return city;
}
const char* Customer::getPassword() const{
    return password;
}
char Customer::getGender() const{
    return gender;
}
int Customer::getSessionCount() const{
    return sessionCount;
}
void Customer::setIsBlocked(bool v){
    isBlocked = v;
}
void Customer::setSessionCount(int v){
    sessionCount = v;
}