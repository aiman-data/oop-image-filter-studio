#include "User.h"
#include <cstring>
#include <iostream>
using namespace std;
User::User(const char* c,const char* p){
    cnic = new char[strlen(c)+1];
    password = new char[strlen(p)+1];
    strcpy(cnic,c);
    strcpy(password,p);
}
User::~User(){
    delete[] cnic;
    delete[] password;
    cnic = nullptr;
    password = nullptr;
}
const char* User::getCNIC() const{
    return cnic;
}

const char* User::getPassword() const{
    return password;
}