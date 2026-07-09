#ifndef Admin_h
#define Admin_h
#include "User.h"
class Admin : public User{
public:
   Admin();
   bool login() override;
   void showmenu() override;
   void manageFilters();
   void manageCustomers();
   void viewAllSessions();
};
#endif