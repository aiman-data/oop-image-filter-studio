#include "pixel.h"
#include "Image.h"
#include "FilterSession.h"
#include "BrightnessFilter.h"
#include "FlipHorizontalFilter.h"
#include "FlipVerticalFilter.h"
#include "RedChannelFilter.h"
#include "BlueChannelFilter.h"
#include "GreenChannelFilter.h"
#include "BoxBlurFilter.h"
#include "ContrastFilter.h"
#include "GrayScaleFilter.h"
#include "InvertFilter.h"
#include "Customer.h"
#include "Admin.h"
#include "CustomerFileManager.h"
#include "ImageFileManager.h"
#include "CatalogFileManager.h"
#include "SessionFileManager.h"
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <iostream>
#include <ctime>
using namespace std;
CustomerFileManager CFM("customers.txt","blocked_cnics.txt");
CatalogFileManager catalog("catalog.txt");
SessionFileManager SFM("sessions.txt");

void generateTimeStamp(char* buffer){
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    int year = t->tm_year + 1900;
    int month = t->tm_mon + 1;
    int day = t->tm_mday;
    int hour = t->tm_hour;
    int minute = t->tm_min;
    int second = t->tm_sec;
    int i = 0;
    //writing year digits(4 digits)
    buffer[i++] = '0' + (year/1000);
    buffer[i++] = '0' + (year/100%10);
    buffer[i++] = '0' + (year/10%10);
    buffer[i++] = '0' + (year%10);
    //writing month digits(2 digits)
    buffer[i++] = '0' + (month/10);
    buffer[i++] = '0' + (month%10);
    //writing day digits(2 digits)
    buffer[i++] = '0' + (day/10);
    buffer[i++] = '0' + (day%10);

    buffer[i++] = '_';
    //writing hour digits(2 digits)
    buffer[i++] = '0' + (hour/10);
    buffer[i++] = '0' + (hour%10);
    //writing minute digits(2 digits)
    buffer[i++] = '0' + (minute/10);
    buffer[i++] = '0' + (minute%10);
    //writing second digits(2 digits)
    buffer[i++] = '0' + (second/10);
    buffer[i++] = '0' + (second%10);

    buffer[i] = '\0';
}
void generateFileName(const char* cnic,const char* timestamp,char* buffer){
    int i = 0;
    int j = 0;
    while(cnic[j] != '\0'){
        buffer[i++] = cnic[j++];
    }
    buffer[i++] = '_';
    j = 0;
    while(timestamp[j] != '\0'){
        buffer[i++] = timestamp[j++];      
    }
    buffer[i++] = '.';
    buffer[i++] = 'p';
    buffer[i++] = 'n';
    buffer[i++] = 'g';
    buffer[i] = '\0';
}
// simple CNIC validation: expect 13 digits (adjust if your CNIC length differs)
bool validateCNIC(const char* cnic){
    if(cnic == nullptr) return false;
    int len = strlen(cnic);
    if(len != 13) return false;
    for(int i=0;i<len;i++){
        if(cnic[i] < '0' || cnic[i] > '9') return false;
    }
    return true;
}
bool validatePassword(const char* pass){
        if(pass == nullptr) return false;
        if(strlen(pass) != 9) return false;
        bool hasUpper = false;
        bool hasDigit = false;
        for(int i=0;i<9;i++){
                unsigned char ch = static_cast<unsigned char>(pass[i]);
                if(std::isupper(ch)) hasUpper = true;
                if(std::isdigit(ch)) hasDigit = true;
        }
        return hasUpper && hasDigit;
}
Filter* createFilter(int id){
    switch(id){
        case 1:  return new GrayScaleFilter();
        case 2:  return new InvertFilter();
        case 3:  {int amount;
                cout << "Enter brightness amount (-100 to +100): ";
                cin >> amount;
                 return new BrightnessFilter(amount);
               }
        case 4:  return new ContrastFilter();
        case 5:  return new RedChannelFilter();
        case 6:  return new GreenChannelFilter();
        case 7:  return new BlueChannelFilter();
        case 8:  return new BoxBlurFilter();
        case 9:  return new FlipHorizontalFilter();
        case 10: return new FlipVerticalFilter();
        default: return nullptr;
    }
}
void showMainMenu(){
    cout << "-------------Main Menu--------------" << endl;
    cout << "1. Admin Login" << endl;
    cout << "2. Customer Login" << endl;
    cout << "3. Register as Customer" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: " << endl;
}
void registerCustomer(){
    cout << "=================================" << endl;
    cout << "      Customer Registration      " << endl;
    cout << "=================================" << endl;
    char cnic[20];
    char pass[20];
    char confirmPass[20];
    char name[100];
    char phone[20];
    char city[50];
    char gender[5];
    while(true){
        cout << "Enter your CNIC (without dashes): ";
        cin >> cnic;
        if(!validateCNIC(cnic)){
          cout << "Invalid CNIC. Try again!" << endl;
          continue;
        }
        if(CFM.searchbyCNIC(cnic) != nullptr){
            cout << "CNIC already registered." << endl;
            continue;
        }
        break;
    }
    while(true){
        cout << "Enter password (9 characters, at least 1 uppercase and 1 digit): ";
        cin >> pass;
        if(!validatePassword(pass)){
            cout << "Invalid password. Try again!" << endl;
            continue;
    }
    cout << "Confirm password: ";
    cin >> confirmPass;
    if(strcmp(pass,confirmPass) != 0){
        cout << "Passwords do not match. Try again!" << endl;
        continue;
    }
    break;
}
  cout << "Enter your name: ";
  cin.ignore(1000,'\n');
  cin.getline(name,100);
  cout << "Enter gender:";
  cin >> gender;
  cout << "Enter city: ";
  cin >> city;
  cout << "Enter your phone number: ";
  cin >> phone;
  //saving customer information
  Customer* c = new Customer(cnic,pass,name,phone,city,gender[0]);
  bool success = CFM.addCustomer(c);
  if(!success){
    delete c;
  }
}
void CustomerSession(Customer* customer){
    Image* currentImage = nullptr;
    FilterSession session;
    Filter* pipeline[20];
    int pipelineCount = 0;
    char pipelineStr[500];
    pipelineStr[0] = '\0';
    int choice;
    while(true){
        customer->showmenu();
        cin >> choice;
        if(choice == 1){
            catalog.displaycatalog();
        }

        else if(choice == 2){
            char path[200];
            cout << endl;
            cout << "=======OPTIONS TO LOAD IMAGE========" << endl;
            cout << "1. Load from file(JPG/PNG)" << endl;
            cout << "2. Generate test pattern" << endl;
            cout << "Enter your choice: ";
            int imgChoice;
            cin >> imgChoice;
            if(imgChoice == 1){
                cout << "Enter image path: ";
                cin >> path;
                bool loaded = ImageFileManager::loadImage(path,currentImage);
                if(loaded){
                    cout << "ASCII preview of the loaded image: " << endl;
                    currentImage->displayASCII();
                    // session does not store the image in this implementation
                }
            }
            else if(imgChoice == 2){
                if(currentImage != nullptr){
                    delete currentImage;
                }
                currentImage = new Image(40,20);
                for(int i=0;i<20;i++){
                    for(int j=0;j<40;j++){
                        if(j<13)
                            currentImage->at(i,j) = Pixel(200,60,60);
                        else if(j<26)    
                            currentImage->at(i,j) = Pixel(60,200,60);
                        else
                            currentImage->at(i,j) = Pixel(60,60,200);
                    }
                }
                cout << "Test pattern generated." << endl;
                cout << "Size: 40 x 20" << endl;
                currentImage->displayASCII();
                // session does not store the image in this implementation
            }
            for(int i=0;i<pipelineCount;i++){
                delete pipeline[i]; 
                pipeline[i] = nullptr;
            }
            pipelineCount = 0;
            pipelineStr[0] = '\0';
            session.clear();
        }

        else if(choice == 3){
            if(currentImage == nullptr){
                cout << "No image loaded. Load an image first!" << endl;
                continue;
            }
            cout << endl;
            cout << "======Build Pipeline======" << endl;
            session.ShowPipeline();
            catalog.displaycatalog();
            cout << "Enter filter ID to add to pipeline (0 to stop): ";
            int id;
            while(true){
                cin >> id;
                if(id==0)
                  break;
                  if(!catalog.isEnabled(id)){
                    cout << "Filter id " << id << "is currently diabled. Choose another."<<endl;
                    continue;
                  }
                  if(pipelineCount >= 20){
                    cout << "Pipeline is full. Cannot add more filters." << endl;
                    break;
                  }
                  Filter* f = createFilter(id);
                  if(f == nullptr){
                    cout << "Invalid filter ID. Try again!" << endl;
                    continue;
                  }
                  pipeline[pipelineCount] = f;
                  pipelineCount++;
                  session.addFilter(f);
                  if(strlen(pipelineStr) > 0)
                    strcat(pipelineStr,">");
                    strcat(pipelineStr,f->getName());
                    session.ShowPipeline();
                    cout << "Add another filter (0 to stop): ";
                }
                    cout << endl;
                    cout << "Pipeline ready "<< pipelineCount <<" filters added." << endl;                
            }
            else if(choice == 4){
                if(currentImage == nullptr){
                    cout << "No image loaded. Load an image first(option 2)" << endl;
                    continue;
                }
                if(pipelineCount == 0){
                    cout << "Build a pipeline first(option 3)" << endl;
                    continue;
                }
                cout << "+++++++++++Applying Pipeline+++++++++++" << endl;
                session.ShowPipeline();
                session.applyAll(*currentImage);
                cout << "      Final Result      " << endl;
                currentImage->displayASCII();
                cout << "save the result? (y/n): ";
                char saveChoice;
                cin >> saveChoice;
                if(saveChoice == 'y' || saveChoice == 'Y'){
                    char timestamp[30];
                    char outputPath[200];
                    generateTimeStamp(timestamp);
                    generateFileName(customer->getCNIC(),timestamp,outputPath);
                    bool saved = ImageFileManager::saveImage(outputPath,*currentImage);
                    if(saved){
                        SFM.append(customer->getCNIC(),timestamp,pipelineStr,outputPath);
                        customer->setSessionCount(customer->getSessionCount() + 1);
                        CFM.saveAll();
                        cout << "Image saved as: " << outputPath << endl;
                    }
                }
                for(int i=0;i<pipelineCount;i++){
                    delete pipeline[i]; 
                    pipeline[i] = nullptr;
            }
            pipelineCount = 0;
            pipelineStr[0] = '\0';
            session.clear();        
        }

        else if(choice == 5){
            SFM.loadForCNIC(customer->getCNIC());
        }
        else if(choice == 6){
            cout << "Logging out..." << endl;
            if(currentImage != nullptr){
                delete currentImage;
                currentImage = nullptr;
            }
                for(int i=0;i<pipelineCount;i++){
                    delete pipeline[i]; 
                    pipeline[i] = nullptr;
                }
            break;
        }
        else{
            cout << "Invalid choice. Please enter a valid option." << endl;
        }
    }
}
void CustomerLoginFlow(){
    char cnic[20];
    char pass[20];
    int attempts = 0;
    cout <<"=========CUSTOMER LOGIN=========" << endl;
    while(attempts < 3){
        cout << "Enter CNIC:";
        cin >> cnic;
        cout << "Enter password: ";
        cin >> pass;
        Customer* found = CFM.searchbyCNIC(cnic);
        if(found == nullptr){
            attempts++;
            cout << "CNIC not found. Try again!" << endl;
            continue;
        }
        //checking password
        if(strcmp(found->getPassword(),pass) != 0){
            attempts++;
            cout << "Incorrect password. Try again!" << endl;
            continue;
        }
        //checking if blocked
        if(found->getIsBlocked()){
            cout << "Your account is blocked. Contact admin." << endl;
            return;
        }

        cout << "Login successful. Welcome, " << found->getName() << endl;
        CustomerSession(found);
        return;
    }
    cout << "Too many failed attempts. Returning to main menu." << endl;
}
void AdminFlow(){
    Admin admin;
    bool loggedIn = admin.login();
    if(!loggedIn){
        cout << "Returning to main menu." << endl;
        return;
    }
    int choice;
    while(true){
        admin.showmenu();
        cin >> choice;
        if(choice == 1){    //manages filter catalog
            cout << "=========Manage Filter Catalog=========" << endl;
            catalog.displaycatalog();
            cout << "Enter filter ID to toggle (0 to stop): ";
            int id;
            cin >> id;
            if(id != 0){
                catalog.toggle(id);
                catalog.displaycatalog();
            }           
        }
        else if(choice == 2){   //manage customers
            cout << "=========Manage Customers=========" << endl;
            cout << "1. View all customers" << endl;
            cout << "2. Search by CNIC" << endl;
            cout << "3. Search by name" << endl;    
            cout << "4. Block a customer " << endl;
            cout << "5. Delete a customer" << endl;
            cout << "6. Go back" << endl;
            cout << "===================================" << endl;
            cout << "Enter your choice: ";
            int subChoice;
            cin >> subChoice;
            if(subChoice == 1){
                CFM.displayAll();
            }
            else if(subChoice == 2){
                char cnic[20];
                cout << " Enter CNIC to search: ";
                cin >> cnic;
                Customer* c = CFM.searchbyCNIC(cnic);
                if(c){
                    cout << "Found: " << c->getName() << endl;
                    cout << "City: " << c->getCity() << endl;
                    cout << "Phone: "<< c->getPhone() << endl;
                    cout << "Blocked: " << (c->getIsBlocked() ? "Yes" : "No") << endl;
                }
                else{
                    cout << "Customer not found." << endl;
                }
            }
            else if(subChoice == 3){
                char name[100];
                cout << "Enter name: " << endl;
                cin.ignore();
                cin.getline(name,100);
                Customer* c = CFM.searchbyName(name);
                if(c){
                    cout << "Found CNIC: " << c->getCNIC() << endl;
                    cout << "City: " << c->getCity() << endl;
                }
                else{
                    cout << "Customer not found." << endl;
                }
            }
            else if(subChoice == 4){
                char cnic[20];
                cout << "Enter CNIC to block: ";
                cin >> cnic;
                CFM.block(cnic);
            }
            else if(subChoice == 5){
                char cnic[20];
                cout << "Enter CNIC to delete: ";
                cin >> cnic;
                CFM.deleteRecord(cnic);
            }
            else if(subChoice == 6){
                continue;
            }
            else{
                cout << "Invalid choice. Returning to admin menu." << endl;
            }
        }

        else if(choice == 3){
            SFM.displayAll();
        }
        else if(choice == 4){
            cout << "Admin logging out..." << endl;
            break;
        }
        else{
            cout << "Invalid choice. Please enter a valid option." << endl;
        }
    }
}
int main(){
    cout << "-------------------------------" << endl;
    cout << "      IMAGE FILTER APPLICATION      " << endl;
    cout << "-------------------------------" << endl;
    CFM.loadAll();
    catalog.load();
    cout << "Welcome to the Image Filter Application!" << endl;
    int choice;
    do{
        showMainMenu();
        cin >> choice;
        if(choice == 1){
            AdminFlow();
        }
        else if(choice == 2){
            CustomerLoginFlow();
        }
        else if(choice == 3){
            registerCustomer();
        }
        else if(choice == 4){
            cout << "Thankyou for using the application. Goodbye!" << endl;
            break;
        }
        else{
            cout << "Invalid choice, try again!" << endl;
        }
    }
    while(true);
}