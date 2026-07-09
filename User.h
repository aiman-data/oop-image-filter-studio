#ifndef USER_H
#define USER_H
class User{
protected:
  char* cnic;
  char* password;  
public:
  User(const char* cnic,const char* password);
  virtual ~User();
  const char* getCNIC() const;
  const char* getPassword() const;
  virtual bool login() = 0;
  virtual void showmenu() = 0;   
};
#endif