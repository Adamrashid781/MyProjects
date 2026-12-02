
// Sadam Rashid
// InvInq.cpp
// Caleb Fowler, CISP 400 
// 03/10/2023

#include <iostream> 
#include <ctime> 
#include <iomanip> 

using namespace std; 

class InVal {
public: 
// Specification B4 - Inventory Entry Input Validation
    static int checkID() ;
    static int checkQuantity();
    // check Whole Sale Cost 
    static int checkWSC();
    static char checkMenu() ;
    static int checkItemEdit(int ) ;  
};
int InVal::checkID(){
    int thisID , testID ; 
    
    cin >> thisID ; 
    testID = thisID/10000 ;
    // write code to check for duplicate ID's
    cout << endl << testID << endl ; 
    while(!cin || testID > 10 || testID < 1){

        cin.clear() ; 
        cin.ignore(100, '\n') ; 
        cout << "Enter a 5 digit value only. No letters or special characters. " ; 
        cin >> thisID ; 
        testID = thisID/10000 ;
        cout << endl << testID << endl ;
        if(cin && testID >= 1 && testID <= 10){
            break ; 
        }
    }
    cin.clear() ;
    cin.ignore(100, '\n') ;
    return thisID ; 
}
int InVal::checkQuantity(){
    int thisQuantity ; 
    cin >> thisQuantity ; 
    while(!cin || thisQuantity <= 0 ){
        cin.clear() ; 
        cin.ignore(250,'\n') ; 
        cout << "ERROR: Enter a quiantity greater than 0, and only numeric values: " ;
        cin >> thisQuantity ; 
        if(cin && thisQuantity > 0 ) break ;  
    }
    cin.clear() ;
    cin.ignore(100, '\n') ;
    return thisQuantity ; 
}
int InVal::checkWSC(){
    int thisWSC ;
    cin >> thisWSC ; 
   while(!cin || thisWSC <= 0 ){
        cin.clear() ; 
        cin.ignore(100,'\n') ; 
        cout << "ERROR: Enter a quantity greater than 0, and only numeric values: " ;
        cin >> thisWSC ; 
        if(cin && thisWSC > 0 ) break ;  
    }
    cin.clear() ;
    cin.ignore(100, '\n') ;
    return thisWSC ; 
}

// Specification C4 - Menu Input Validation
char InVal::checkMenu(){
    char thisInput ; 
    cin >> thisInput ; 
    // thisInput = toupper(thisInput) ; 
    // cout << thisInput << endl ; 
    while(!cin && (thisInput != 'a' || thisInput != 'd' || thisInput != 'e' || thisInput != 'p' || thisInput != 'q') ){
        cin.clear() ;
        cin.ignore(250, '\n') ; 
        cout << "ERROR: Enter a valid letter from the menu (A/a, D/d, E/e, P/p, Q/q)\n" ; 
        cin >> thisInput ; 
        thisInput = toupper(thisInput) ; 
        if(cin || thisInput != 'a' || thisInput != 'd' || thisInput != 'e' || thisInput != 'p' || thisInput != 'q' ) break ; 
    }
    cin.clear() ;
    cin.ignore(100, '\n') ;
    return thisInput ; 
}

int InVal::checkItemEdit(int size){
    int thisEdit ; 
    cin >> thisEdit ; 
    thisEdit -= 1 ; 
    while(!cin || thisEdit >= size || thisEdit < 0){
        cin.clear() ; 
        cin.ignore(100, '\n') ;
        cout << "ERROR: Enter a valid inventory item number between 1 and " << size << endl ; 
        cin >> thisEdit ; 
        thisEdit -= 1 ; 
        if(cin && thisEdit >= 0 && thisEdit < size) break ; 
    }
    cin.clear() ;
    cin.ignore(100, '\n') ;
    return thisEdit ; 
}

class colortext {
    int ansicode = 0 ;

public: 
    char setcolor(int c){       // SETTER 
        ansicode = c ;
        return c ;
    }

    string print(string s){      // GETTER
        string sout ;
        sout+= "\033[0;" ;
        sout += to_string(ansicode) ; 
        sout += "m" ;
        sout += s ; 
        sout += "\033[0m" ;
        return sout ;
    }

} ; 

// Specification B1 - Date class
class Date {
    
private:
    int mo, da, yr ;

public: 
// defualt contructor 
    Date(){
        time_t base = time(0) ;
        tm* now = localtime(&base) ; 
        mo = now-> tm_mon + 1 ;
        da = now-> tm_mday ;
        yr = now-> tm_year + 1900 ;
    } ;
    // contructor to set manual date 
    Date(int m, int d, int y){
        setDate(m, d, y) ;
    }
    void setDate(int m, int d, int y) ;
    void PrintDate() ;
    void getDate() ;
    void componentTest() ; 

} ;
void Date::getDate(){
    time_t result = time(0);
    string DateAdded2I ; 
    DateAdded2I = asctime(localtime(&result)) ;
    
}

void Date::setDate( int m, int d, int y ) {
    mo = m , da = d, yr = y ;
}

void Date::PrintDate(){
    cout << to_string(mo) <<  ":" << to_string(da) << ":" << to_string(yr) ;   
} 

void Date::componentTest(){
    Date test;
    test.setDate(4, 21, 2001) ;
    
}

// Specification B2 - RandNo Class
class RandNo{
    friend istream& operator >> (istream& in, RandNo& c) ;
protected: 
    RandNo(){
        setSeedBool = false ;
    } ; 
     

private: 
bool setSeedBool = false ;
int seed = 0 ;
public:  
// Specification B3 - Singleton Design Pattern
// singleton design pattern 
    RandNo(const RandNo&) = delete ; 
    RandNo( RandNo&&) = delete ;
    RandNo& operator=( const RandNo&) = delete ;
    RandNo& operator=( const RandNo&&) = delete ;
    
    static RandNo& getInstance(){
        static RandNo Instance ; 
        return Instance ; 
    }
    void setseed(int seed){
         this-> seed = seed ;
    }
    float randNumGen(){
        float x  ;
        if(!setSeedBool){
            if(seed == 0){
                srand(time(nullptr)) ; 
            }
            else srand(seed) ;
            setSeedBool = true ; 
        }
    x = (10 + (rand() % 50)) ;
    x = x / 100 ; 
    return x ;
    }     
};
// Specification A3 - Overload operator»
// This object knows what fields it needs to input 
istream& operator >> (istream& in, RandNo& c) {
cout << "Would you like to set seed?(y/n) "; 
char input ; 
in >> input ; 
if(input == 'y'){cout << "\nInput integer: " ; in >> c.seed ;}

else c.seed = 0 ; 

return in;
}

class Inventory {
    friend ostream& operator << (ostream& out, const Inventory& c);
     
private: 
    int ID = 0 ;
    int Quantity = 0 ; 
    int WholeSaleCost = 0 ;
    float RetailCost = 0 ;    // increase wholesale cost by 10-50 %
    Date di; 
     
    
public:  
    void ComponentTest() ; 
    // Specification C2 - Dynamic Array
    int newItem(Inventory*& ptr, int );
    int deleteItem(Inventory*& ptr, int) ;
    // End of C2 - Dynamic Array
    void editItem(Inventory*& ptr, int ) ;
    void PrintDate(){
        di.PrintDate() ; 
    }

    // int checkID(int a){

    // } ;
    

    string printItems(Inventory* ptr, int size){
        string x ; 

    const int red = 31 ;
    colortext  Red;
    Red.setcolor(red); 
    for(int i = 0; i < size ; i++){
    cout << Red.print("Item ") << Red.print(to_string(i+1)) ;
    cout << "\nID: " << ptr[i].ID << endl ;
    cout << "Quantity on hand: " << ptr[i].Quantity << endl ;
    cout << "Wholesale cost: " << ptr[i].WholeSaleCost << endl ; 
    cout << "Retail Cost: " << ptr[i].RetailCost << endl ;
    cout << "Date added: " ;
    ptr[i].PrintDate() ;
    cout << endl ; 
    }

    return x ;
}

} ;
// Specification A2 - Overload operator«
// This object now knows how to print itself
ostream& operator << (ostream& out, const Inventory& c) {
out << c.ID << endl ;
out << c.Quantity << endl ; 
out << c.WholeSaleCost << endl ;
out << c.RetailCost << endl ;  

// to print the date for the specific object you want, you have to print the date on its own after this function call. 
return out;
}

int Inventory::newItem(Inventory*& ptr, int size ){
   
    // Specification C3 - Resize Array
    int newSize = size + 1 ; 
    Inventory* pTemp = new Inventory[newSize] ;


    for(int i = 0; i < size; i++){
        pTemp[i] = ptr[i] ; 
    }
    for(int i = size; i < newSize; i++){
        cout << "Enter the ID Number: " ;
        pTemp[i].ID = InVal::checkID() ; 
        cout << "\nEnter the price you acquired the item at: " ;
        pTemp[i].WholeSaleCost = InVal::checkWSC() ;
        cout << "How much is on hand: " ; 
        pTemp[i].Quantity = InVal::checkQuantity() ;      
                         // below acts as if it created an instance (until the . )
        pTemp[i].RetailCost = pTemp[i].WholeSaleCost * (1 + RandNo::getInstance().randNumGen() );
    }
    delete[] ptr ;
    ptr = pTemp ;
    pTemp = nullptr ;
    size = newSize ; 
   

    return size ;

} 

int Inventory::deleteItem(Inventory*& ptr, int size ){
    int newSize = size - 1 ; 

    Inventory* pTemp = new Inventory[newSize] ;
    for(int i = 0; i < newSize; i++){
        pTemp[i] = ptr[i] ; 
    }
   
    delete[] ptr ;
    ptr = pTemp ;
    pTemp = nullptr ;
    size = newSize ; 
   
    return size ;
}

// Specification A1 - Edit Inventory
void Inventory::editItem(Inventory*& ptr, int size) {
    int itemEdit ; 
    printItems(ptr, size) ; 
    cout << "What item do you want to edit? " ;
    itemEdit = InVal::checkItemEdit(size) ; ;
     
        cout << "Enter the ID Number: " ;
        ptr[itemEdit].ID = InVal::checkID(); 
        cout << "\nEnter the price you acquired the item at: " ;
        ptr[itemEdit].WholeSaleCost = InVal::checkWSC() ;
        cout << "How much is on hand: " ;
        ptr[itemEdit].Quantity = InVal::checkQuantity() ;       // below acts as if it created an instance (until the . )
        ptr[itemEdit].RetailCost = ptr[itemEdit].WholeSaleCost * (1 + RandNo::getInstance().randNumGen() );
     
}
void Inventory::ComponentTest(){
    if(ID == 0){ cout << "\nID Test Passed\n" ; } 
        else{cout << "ID Test Failed" ; }
    if(WholeSaleCost == 0) {cout << "Whole Sale Cost Test Passed\n" ; } 
        else{cout << "Whole Sale Cost Test Failed" ; }
    if(Quantity == 0 ){cout << "Quantity Test Passed\n" ; }
        else{cout << "Quantity Test Failed" ; }
    if(RetailCost == 0 ){ cout << "Retail Cost Test Passed\n" ; }
        else{cout << "Retail Cost Test Failed" ; }   
}


void unitTest() ;
void ProgramGreeting(string, int, int, int);
void ProgramEnding(string );


int main(){ 
    // Specification A4 - UnitTest() function in main()
    unitTest() ; 
    ProgramGreeting("\nInventory Inquisitor program\nTodays Date: ", 3, 10, 2023);
    // when makng the random number generator
    // use ctime( a hardcoded number, not 0)
    int size = 0 ;
    bool QuitProg = false ; 
    cin >> RandNo::getInstance() ; 
    
    
    Inventory* ptr = new Inventory[size] ; 

    char option ;
    bool keepGoing = true ;
    do{
        // Specification C1 - Alpha Menu
        cout << "\n<A>dd Inventory\n";
        if(size >= 1){
            cout << "<D>elete Inventory\n<E>dit Inventory\n" ; 
        }
        cout << "<P>rint Inventory\n<Q>uit Program\n" ; 
        option = InVal::checkMenu() ; 
        option = toupper(option) ; 
        // cout << "The letter inputed has been converted to a " << option << endl ; 
        switch(option){
            case 'A' :  // cout << "Case Add is firing" << endl ;
                        size = ptr-> newItem(ptr, size ) ;
                         
                break ; 
            
            case 'D' :  // cout << "Case delete is firing" << endl ;
                        size = ptr-> deleteItem(ptr, size ) ; 
                break ; 
            
            case 'E' :  // cout << "Case edit is firing" << endl ;
                        ptr-> editItem(ptr, size) ; 
                break ; 
           
            case 'P' :  // cout << "Case print is firing" << endl ;
                        ptr->printItems(ptr, size) ; ;
                break ; 
            
            case 'Q' :  // cout << "Case quit is firing" << endl ;
                        keepGoing = false ; ;
                        
                break ; 
        }
    }while(keepGoing) ; 

delete[] ptr ; 
ProgramEnding("Have a nice day" );

}

void unitTest(){
    Inventory test ;
    Date Bday;
    Date start ;
    test.ComponentTest() ; 

}
void ProgramGreeting(string str, int m, int d, int y) {

cout << "\n\n" << "Hello Professor Fowler, welcome to my AWESOME " << str << m << "/" << d << "/" << y << endl ;
}

void ProgramEnding(string  str) { 
cout << "The code is all done!!!! GOOD JOB\n" << str << "\n\n" ;

}