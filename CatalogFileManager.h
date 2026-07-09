#ifndef CatalogFileManager_h
#define CatalogFileManager_h
const int maxFilters = 10;
struct FilterInfo{
    int id;
    char name[50];
    char catagory[50];
    bool enabled;

};
class CatalogFileManager{
    char filename[50];    //catalog.txt
    FilterInfo catalog[maxFilters];
    int count;
public:
    CatalogFileManager(const char* filename);
    int splitLine(const char* line,char fields[][100],int maxFields)const;
    void load();
    void save();
    void toggle(int id);  
    void displaycatalog() const;
    bool isEnabled(int id) const; 
    int getCount() const;
};
#endif