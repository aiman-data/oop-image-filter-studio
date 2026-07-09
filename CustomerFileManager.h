#ifndef CustomerFileManager_h
#define CustomerFileManager_h
#include "Customer.h"
const int maxCustomers = 100;
class CustomerFileManager{
  int count;
  char filename[256];
  char blockedFile[256];
  Customer* customers[maxCustomers];
  int splitLine(const char* line, char fields[][150], int maxFields) const;
  bool isCnicBlocked(const char* cnic) const;
public:
  CustomerFileManager(const char* filename);
  CustomerFileManager(const char* filename,const char* blockedFile);
  ~CustomerFileManager();
  void loadAll();
  void saveAll();
  Customer* searchbyCNIC(const char* cnic) const;
  Customer* searchbyName(const char* name) const;
  bool addCustomer(Customer* c);
  void block(const char* cnic);
  void deleteRecord(const char* cnic);
  void displayAll() const;
  int getCount() const;
};
#endif
