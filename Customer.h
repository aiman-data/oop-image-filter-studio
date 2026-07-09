#ifndef Customer_h
#define Customer_h
#include "User.h"
class Customer : public User{
private:
  char* name;
  char* city;
  char* phone;
  char gender;
  bool isBlocked;
  int sessionCount;    
public:
  Customer();
  Customer(const char* cnic,const char* password,const char* name,const char* phone,const char* city,const char gender);
  ~Customer();
  bool login() override;
  void showmenu() override;
  void viewHistory();
  void buildPipeline();
  void loadImage(const char* path);

  bool getIsBlocked() const;
  const char* getName() const;
  const char* getPhone() const;
  const char* getCity() const;
  const char* getPassword() const;
  char getGender() const;
  int getSessionCount() const;

  void setIsBlocked(bool v);
  void setSessionCount(int v);
};
#endif