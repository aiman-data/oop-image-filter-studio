#include <iostream>
#include <cstring>
#include "Admin.h"
using namespace std;
const char* Admin_cnic = "1234567890";
const char* Admin_password = "admin2606"; 
Admin::Admin() : User(Admin_cnic,Admin_password){
  cout << "Admin created with CNIC: " << cnic << " and password: " << password << endl;
}
bool Admin::login(){
    char input_cnic[20];
    char input_password[20];
    cout << endl;
    cout << "-----------Admin Login-----------" << endl;
    cout << "Enter CNIC: ";
    cin >> input_cnic;
    cout << "Enter Password:";
    cin >> input_password;
    if(strcmp(input_cnic,cnic) == 0 && strcmp(input_password,password) == 0){
        cout << "Login successful!" << endl;
        return true;
 }
    else{
        cout << "Invalid CNIC or password. Login failed!" << endl;
        return false;
    }
}
void Admin::showmenu(){
    cout << endl;
    cout << "-----------Admin Menu-----------" << endl;
    cout << "1. Manage Filters" << endl;
    cout << "2. Manage Customers" << endl;
    cout << "3. View All Sessions" << endl;
    cout << "4. Logout" << endl;
    cout <<"--------------------------------" << endl;
    cout << "Enter your choice: ";
}
void Admin::manageFilters(){
    cout << endl;
    cout << "=====Manage Filters Catalog=====" << endl;  
}
void Admin::manageCustomers(){
    cout << endl;
    cout << "=====Manage Customers=====" << endl;
}
void Admin::viewAllSessions(){
    cout << endl;
    cout << "=====View All Sessions=====" << endl;
    cout << "Will connect to sessionFileManager"<< endl;
}