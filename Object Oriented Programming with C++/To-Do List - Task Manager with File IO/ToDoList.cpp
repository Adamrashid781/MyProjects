

// Sadam Rashid
// TO-DO LIST
// Professor Caleb fowler, CISP 400
// 03/28/2023


#include <iostream>
#include <string>
#include <iomanip> 
#include <fstream>  // For file IO (Input/Output)

using namespace std ;

class Date {
    
private:
    int mo, da, yr ;
    string array ; 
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
    string getDate() ;
    void componentTest() ; 

} ;
string Date::getDate(){
    time_t result = time(0);
    char array[11] ; 
    strftime(array, 11, "%m/%d/%y", localtime(&result) ) ; 
    return string(array) ; 
    
    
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

class Todo {
    friend istream& operator >> (istream& in, Todo& c);
    friend ostream& operator << (ostream& out, const Todo& c);
public:  
    Date d1 ; 
    string todoitem ; 
    string currentDate = d1.getDate() ;
    bool isShown = true ;
    // Specification A4 - Overload Constructor  
    Todo(){
        todoitem = "This is an empty ToDo\n" ; 
        currentDate = "99/99/99" ; 
    }
    // Specification A1 - Overload Copy Constructor
    Todo(const Todo& ptr){
        todoitem = ptr.todoitem ;
        currentDate = ptr.currentDate ; 
    }
    static void componentTest() ; 
    void printDate(){d1.PrintDate()  ; }
    int enterTodo(string, Todo*& , int );    // To input a ToDo
    void displayTodo(Todo*& , int ) ;        // To print ToDo's with ? 
    void removeTodo(Todo*& , int ) ;                       // To remove a ToDo from file 
    // Specification B4 - Persistence (Thse two methods below)
    int openfile(Todo*&);                         // To pull the size and Todo's from previous run
    void closefile(Todo*&, int ) ;                       // To put Todo's with true bool in file

    // Specification A2 - Overload Assignment Operator
    Todo& operator=(const Todo& ptr){
        if(this != &ptr){
            todoitem = ptr.todoitem ;
            currentDate = ptr.currentDate ; 
        }
        // cout << "This is workinggggg\n" ; 
        return *this ; 
    }
};
int Todo::enterTodo(string todo, Todo*& ptr, int size){
    int size2 = 0 ;
    size2 = size + 1 ; 
    Todo* pTemp = new Todo[size2] ; 
    if(size > 0){
        for(int i = 0; i < size; i++){
            if(ptr[i].isShown == false){
                pTemp[i].isShown = false ;
            }
            else {
                // pTemp[i].todoitem = ptr[i].todoitem ; 
                // pTemp[i].currentDate = ptr[i].currentDate ;
                pTemp[i] = ptr[i] ; 
                cout << "\ncopying todo " << i + 1 << endl << pTemp[i].todoitem << endl ;
            } 
        }
    }
    // cout << "\nThis is the string you want to add to the array: " << todo << endl ; 
    for(int i = size; i < size2; i++){
        if(todo.length() > 2){
            pTemp[i].todoitem = todo ;
            pTemp[i].currentDate = d1.getDate() ;  
        }
        
        // cout <<"This is inside the loop: " <<  pTemp[i].todoitem << endl ; 
    }

   
    delete[] ptr ;
    ptr = pTemp ;
    pTemp = nullptr ;
    size = size2 ; 

    return size ; 
    
} 

void Todo::displayTodo(Todo*& ptr, int size){
    cout << "\nYour current ToDo's\n" ; 
    for(int i = 0; i < size; i++){
        // cout << i << ". " <<  ptr[i].todoitem << endl ; 
        // cout << ptr[i].printDate() ; 
        if(ptr[i].isShown == true){
            cout << i+1 << ". " << ptr[i] << endl ; // overloaded << operator call 
            // cout << endl << ptr[i].isShown << endl ; 
        }
    }
     
}
void Todo::removeTodo(Todo*& ptr, int size) {
    ptr-> displayTodo(ptr, size) ; 
    cout << "What ToDo would you like to remove? " ;
    int remove_this ; 
    cin >> remove_this ; 
    remove_this -= 1; 
    while(!cin || remove_this > size-1 || remove_this < 0){
        cin.ignore(10, '\n') ; 
        cin.clear() ; 
        cout << "ERROR: Enter one of the ToDo's displayed above. " ; 
        cin >> remove_this ; 
        if(cin && remove_this <= size && remove_this >= 1){
            remove_this -= 1 ;
            break ; 
        }
    }
    ptr[remove_this].isShown = false ; 
    cout << "ToDo " << remove_this+1 << " has been removed.\n" ; 
    // cout << endl << ptr[remove_this].isShown << endl ;      // to show if the bool is set to true/false

} 
int Todo::openfile(Todo*& ptr ){
    ifstream openfile ; 
    int data_count = 0 ; 
    string data ; 
    
    openfile.open("ToDoList.txt") ;   // Creats/opens file
    if(!openfile){                    // To let you know if the file opens
        cout << "\nFile failed to open... Sadly\n" ; 
    }
    else{
        openfile >> data_count ;      // Gets the size of ToDo items. Must be the first thing in there
        Todo* temp = new Todo[data_count] ; 
        openfile.ignore(10, '\n') ; 
        cout << "\nData pulled from file...\n" ; 
        for(int i = 0; i < data_count; i++){
            getline(openfile, data, '\n') ;
            temp[i].currentDate = data ; 
            getline(openfile, data, '\n') ; // will get the whole line until a \n 
            temp[i].todoitem = data ; 
            cout << i+1 << ". " << temp[i].currentDate << " " << temp[i].todoitem << endl ; 
        }
        openfile.close() ; 
    delete[] ptr ; 
    ptr = temp ;
    temp = nullptr ; 

    }
    return data_count ;
}
void Todo::closefile(Todo*& ptr, int size ){
    ofstream closefile ;                              // to close the file 
    // closefile.open("ToDoList.txt", ios_base::app); // To keep stuff in file
    closefile.open("ToDoList.txt");                   // To delete stuff from file 
    int size_shown = 0 ; 
    // This looks at the bool for each ToDo and checks if its true, if it is, it will increment 
    // size_shown by 1 and will pass that 'size' to the file instead of the normal array size
    for(int i = 0; i < size; i++){
        if(ptr[i].isShown == true){
            size_shown++ ;     
        }
    }
    closefile << size_shown << "\n"; 

    for(int i = 0; i < size ; i++){
        if(ptr[i].isShown == true){
            closefile << ptr[i].currentDate << "\n" ; 
            closefile << ptr[i].todoitem << "\n";
            cout << "\nTodo " << i+1 << " moved to file.\n" ; 
        } 
    }
    closefile.close() ;      // close the file 
    if(!closefile){
        cout << "\nFile Failed To Close... Sadly\n" ; 
    }
}
// Specification C3 - Test TODO’s
void Todo::componentTest(){
    int size = 5 ; 
    Todo* test = new Todo[size] ; 
    for(int i = 0; i < size; i++){
        test[i].todoitem = " this is test " + to_string(i) ; 
    }
    for(int i = 0; i < size; i++){
        if(test[i].todoitem == " this is test " + to_string(i) && test[i].currentDate == "99/99/99"){
            cout << "Test " << i+1 << " has PASSED\n" ; 
        }
        else{cout << "Test " << i+1 << " has FAILED\n" ;}
    }
}

// Specification C2 - Overload »
istream& operator >> (istream& in, Todo& c) {   // In Stream overload 
in >> c.todoitem ;
return in;
}

// Specification C1 - Overload «
ostream& operator << (ostream& out, const Todo& c) {
out << c.currentDate << "   " ;  
out << c.todoitem;

return out;
}

void ProgramGreeting(string );
void ProgramEnding(string );

void switchInputVal(char& ,string& ) ;

int main() {
Todo::componentTest() ;
ProgramGreeting("\nTo-Do List program\nTodays Date is: ");

// Date d1 ; 
// d1.PrintDate() ; 
// must insert code here to open file and set size inside the file to this size. 
int size = 0 ; 
// Specification C4 - TODO array
Todo* ptr = new Todo[size] ; 
 

string tempString ; 
string thisstring = " " ; 

char symbol ;       // the designator for the switch 
bool keepgoing = true ;  // to keep do/while loop going till quit
do{
cout << "\n+ to add a new ToDo" ;
cout << "\n- to remove a ToDo" ; 
cout << "\n? to display current ToDo's" ; 
cout << "\no to open the file" ; 
cout << "\nq to quit program and write to file " ; 
cout << "\nWhat would you like to do? " ; 
// symbol = switchInputVal() ; 



// tempString = switchInputVal(symbol,  thisstring) ;
switchInputVal(symbol,  thisstring) ;
if(symbol != '-' && symbol != '?' && symbol != '+' && symbol != 'q' && symbol != 'o'){
    cout << "THis is stuck\n" ; 
    cin.ignore('\n') ; 
    while(symbol != '-' && symbol != '?' && symbol != '+' && symbol != 'q'){
        cout << "ERROR: That was an invalid command bro. You can either +, -, ?, o, q.\n" ; 
        cout << "And nothing else. " ; 
        cin >> symbol ; 
        if(symbol == '-' || symbol == '?' || symbol == '+' || symbol == 'q'){
            break ; 
        }
    }
}
// switch(tempString[0]){
    switch(symbol){
    case 'o' :  cout << "\nOpening file...\n" ;
                size = ptr->openfile(ptr) ;         
        break ; 
    // Specification B1 - + Symbol
    case '+':    
            size = ptr-> enterTodo(thisstring, ptr, size) ;
            cout << "\nCase + is firing\n" ; 
        break ; 
    // Specification B2 - ? Symbol
    case '?' :  
            ptr-> displayTodo(ptr, size) ; 
            cout << "\nCase ? is firing\n" ; 
        break ; 
    // Specification B3 - - symbol
    case '-':
            ptr-> displayTodo(ptr, size) ; 
            ptr-> removeTodo(ptr, size) ; 
            // ptr-> displayTodo(ptr, size) ;
            cout << "\nCase - is firing\n" ; 
            cin.clear() ; 
            cin.ignore(10, '\n') ; 
        break ; 
    
    case 'q' :  
                ptr->closefile( ptr, size ) ;
                keepgoing = false ; 
        break ; 

}
}while(keepgoing) ; 


// Dont forget to call the program ending in here
ProgramEnding("Have a nice day" );
delete[] ptr ; 
ptr = nullptr ; 

}

void ProgramGreeting(string str) {

cout << "\n\n" << "Hello Professor Fowler, welcome to my AWESOME " << str  ;

// Specification A3 - System Date
Date pg ; 
pg.PrintDate() ; 
cout << endl ;
}

void ProgramEnding(string  str) { 
cout << "The code is all done!!!! GOOD JOB\n" << str << "\n\n" ;

}

void switchInputVal(char& symbol, string& thisstring ){
     string tempString ; 
    getline(cin, tempString, '\n') ;


  if (tempString.length() > 0) { 
    symbol = tempString[0]; // gets the command 

    if(tempString.length() >= 2){ 
      tempString.erase(0, 2); // removes everything before the string 
    }
  }
  thisstring = tempString ; 

    // return tempString ; 
}