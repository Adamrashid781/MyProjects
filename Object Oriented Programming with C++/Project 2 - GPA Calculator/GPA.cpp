
// Sadam Rashid
// GPA.cpp
// Professor Caleb fowler, CISP 400
// 02/10/2023

#include <iostream>
#include <string>
#include <ctime> 
using namespace std ;

              
struct grade {
    int size = 0 ;
    int GPA = 0 ; 
    int ID = 0 ;
    int average_score = 0 ; 
    bool clean_input = true ;
    char* letterptr = new char[1] ;
    int* scoreptr = new int[1] ;

};

class colortext {
    int ansicode = 0 ;

public: 
    char setcolor(int c){       // SETTER 
        ansicode = c ;
        return c ;
    }

    string print(char s){      // GETTER
        string sout ;
        sout+= "\033[0;" ;
        sout += to_string(ansicode) ; 
        sout += "m" ;
        sout += s ; 
        sout += "\033[0m\n" ;
        return sout ;
    }

} ;
// Specification A1 - Date class
class Date {
private:
    int mo, da, yr ;

public: 
    void setDate(int m, int d, int y) ;
    void getDate(); 
    void Print() ;
    string changeDate() ; 
    void componentTest() ; 

} ;

void Date::setDate( int m, int d, int y ) {
    mo = m , da = d, yr = y ;
}
void Date::getDate(){
    time_t result = time(0);
    cout << asctime(localtime(&result)) ; 
}
void Date::Print(){
    cout << mo << "/" << da << "/" << yr << endl ; 
}

string Date::changeDate(){
    return to_string(mo) + "/" + to_string(da) + "/" + to_string(yr) ; 
}

// Specification A3 - Component Test Method in Date
void Date:: componentTest(){
    Date test;
    test.setDate(4, 21, 2001) ;
    if(test.changeDate() == "4/21/2001" ){
        cout << "PASSED" << endl ;; 
    }
    else 
        cout << "FAILED" << endl ; 
}

void unitTest(); 


// Specification B1 - Dynamic Array 
    // They dynamic array is all of these functions
grade array_add( int& new_size, grade students ) ;
grade array_add_selected( int& new_size, grade students) ;
grade array_delete( int& new_size, grade students) ;
grade array_delete_selected( int& new_size, grade students) ;
void print_grades(grade students ) ;
void ProgramGreeting(string, int, int, int);
void ProgramEnding(string );
void Print_GPA(grade students) ; 
int input_validation( int lo, int hi, string prompt) ; 
int input_validation( int lo, int hi) ;
int input_validation( int hi) ;
int case_add_input_validation( int&, int&, grade students) ;
int case_minus_input_validation( int&, int&, grade students) ;


int main(){
    unitTest() ;
    Date d1 ; 
    int a, b, c ; 

    char yn ;
     
    bool clean = true ;
    do{
        cout << "Would you like to input todays date? (y/n) " ;
        cin >> yn ;
        if(yn == 'y'){
        // Specification A2 - External date initialization
        cout << "Enter todays Date with spaces between the month, day, and year: " ;
        cin >> a >> b >> c ;
        d1.setDate(a, b, c) ;
        d1.Print() ;
        break ; 
        }
        else if(yn == 'n' ){ cout << "Okay we wont update it" << endl ;
         break; 
         }
      }
    while(clean == true) ;

    cout << "\nSystem Date: " ;
    d1.getDate(); 
        // write the program name and todays date below here in the program greeting
    ProgramGreeting("\nGPA program\nTodays Date: ", 2, 15, 2023);
 
    
   
   
    int add_to_size, new_size ;
    char what_to_do ;

    // struct declaration 
    grade students ; 

    cout << "Enter your Student ID number: " ;
    cin >> students.ID ;
    while(!cin ){    // input validation to make sure input meets specific criteria
            cin.clear() ; 
            cin.ignore(100, '\n') ; 
            
                cout << "ERROR: ENTER A VALID INTEGER" << endl ;
                cin.clear() ;
                cin >> students.ID ; 
                if(cin ){
                    break ;
                }
        }
   
    bool quit = true ;
    while(quit){
    cout << "\n1. Add all existing values to new array and add more\n2. Add selected"
    "values and new ones\n3. Subtract\n4. Subtract end values and add new ones\n5. Print scores\n"
    "6. Compute GPA\nOr type 'stop' to quit\t" ;
    
    cin >> what_to_do ;
    
    
    // Specification B3 - Menu Input Validation
    do{ 
        if(what_to_do == '1' || what_to_do == '2' || what_to_do == '3' || what_to_do == '4' ||what_to_do == 's' || what_to_do == '5'|| what_to_do == '6'){
            break ;
        }
        else{
            cout << "ERROR: INVALID INPUT\n" ;
            cin >> what_to_do ;
        }
    }
    while(clean == true) ;
    switch(what_to_do){
       case '1': // add
                // cout << "how many numbers do you wanna add? " ;
                // cin >> add_to_size ; 
                new_size = case_add_input_validation(add_to_size, new_size, students) ;
                students = array_add(new_size, students) ;
                 
           break ;
        
        case '2': // add selected index's 
                // cout << "how many numbers do you wanna add? " ;
                // cin >> add_to_size ; 
                new_size = case_add_input_validation( add_to_size, new_size, students) ;
                students = array_add_selected( new_size, students) ;
            break ; 

        case '3': // add selected index's 
                // cout << "how many numbers do you wanna subtract? " ;
                // cin >> add_to_size ; 
                new_size = case_minus_input_validation( add_to_size, new_size, students) ;
                students = array_delete( new_size, students) ;
            break ; 
        
        case '4': // add selected index's 
                // cout << "how many numbers do you wanna subtract? " ;
                // cin >> add_to_size ; 
                new_size = case_minus_input_validation( add_to_size, new_size, students) ;
                students = array_delete_selected( new_size, students) ;
            break ; 

        case '5' : // Specification C2 - Print Scores
                    cout << "These are your scores:\n" ; 
                    print_grades(students) ;
            break ; 
        
        case '6': // Specification C4 - Compute GPA
                    Print_GPA(students) ;
            break ; 
        
        case 's': // to quit program 
                    quit = false ;
            break ; 


   }
    }

        delete[] students.letterptr ; 
        delete[] students.scoreptr ; 
    ProgramEnding("THIS IS OVERRRRRRRR YEAH\n") ; 
  
}
// Specification B2 - Add Elements
grade array_add( int& new_size, grade students){

    
    // size++ ;
    int* pTempGS = new int[new_size] ;
    // char* ptempGL = new char[new_size] ;
    
 
    int index_input ; 
    cout << "Arrays current values:\n" ; 
    print_grades(students) ;

        // This for loop will set all the previous values to new loop
    for(int i = 0; i < students.size; i++){
        pTempGS[i] = students.scoreptr[i] ;
    }

    
    for(int i = students.size ; i < new_size ; i++){     // Takes new input value for all the elements you want to add
        cout << "\nWhat do you want to add to index " << i + 1 << "? " ; 
        // cin >> index_input ;
        index_input = input_validation( 0, 100, "ERROR: ENTER A VALID NUMBER BETWEEN 0 AND 100" ) ;
        // while(!cin|| index_input > 100){
        //     cin.clear() ; 
        //     cin.ignore(100, '\n') ; 
        //         cout << "ERROR: ENTER A VALID NUMBER BETWEEN 0 AND 100" << endl ;
        //         cin.clear() ;
        //         cin >> index_input ;
        //         if(index_input < 100 && index_input > 0){
        //             break ;
        //         }
        // }
        pTempGS[i] = index_input ; 
    }

    delete[] students.scoreptr ;
    students.scoreptr = pTempGS ;
    pTempGS = nullptr ; 

    delete[] students.letterptr ;
    students.letterptr = nullptr ; 
    students.letterptr = new char[new_size] ; 

    cout << "New added value's in dynamic array: \n" ;
    students.size = new_size ; 
    // cout << "Students size : " << students.size << endl ; 
    print_grades(students) ;

    return students ;
}
grade array_add_selected( int& new_size, grade students){
    
    
    int* pTempGS = new int[new_size] ; 

 
    int index_input, amount ;
    cout << "Arrays current values: \n" ;   // Just displays whats inside current array 
    print_grades(students) ;
    
    
    cout << "\nHow many numbers do you want to add over from the previous array? " ;
    amount = input_validation(0, students.size);
    for(int i = 0 ; i < amount ; i++){      // Adds over numbers of select index's
        cout << "\nWhat index would you like to add over to the new array from the old one? " ;
        // cin >> index_input ;
        // index_input -= 1 ;
        index_input = input_validation( students.size) ;
            // while(!cin || index_input > students.size){    // input validation to make sure input meets specific criteria
            //     cin.clear() ; 
            //     cin.ignore(100, '\n') ; 
                
            //         cout << "ERROR: ENTER A VALID NUMBER BETWEEN 0 AND " << students.size ;
            //         cin.clear() ;
            //         cin >> index_input ;
            //         index_input -= 1 ; 
            //         if(index_input < students.size){
            //             break ;
            //         }
            // }
        pTempGS[i] =  students.scoreptr[index_input] ; 
    }
    for(int i = 0; i < amount; i++){        // Displays values transfered over 
        cout << pTempGS[i] << " " ;
    }
    for(int i = amount ; i < new_size ; i++){
        cout << "\nEnter new values to be added to index " << i + 1 << ": " ;
        // cin >> index_input ; 
        index_input = input_validation( 0, 100, "ERROR: ENTER A VALID NUMBER BETWEEN 0 AND 100" ) ;
        
        pTempGS[i] = index_input ; 
    }


    delete[] students.letterptr ;
    students.letterptr = nullptr ; 
    students.letterptr = new char[new_size] ; 

    delete[] students.scoreptr ;
    students.scoreptr = pTempGS ;
    pTempGS = nullptr ; 

    // for(int i = 0; i < new_size; i++){
    //     students.scoreptr[i] = pTempGS[i] ;
    // }
    
    cout << "New added value's in dynamic array: \n" ;
    
    students.size = new_size ;
    print_grades(students) ;

    return students ; 
}


grade array_delete( int& new_size, grade students){


   // decrease by 1 from right
   // size++ ;
    int* pTempGS = new int[new_size] ;
    // char* ptempGL = new char[new_size] ;
   
   
    cout << "Arrays current values: " ; 
    print_grades(students) ;

        // This for loop will set all the previous values to new loop from left to right 
    for(int i = 0; i < new_size; i++){
        pTempGS[i] = students.scoreptr[i] ;
    }

    delete[] students.letterptr ;
    students.letterptr = nullptr ; 
    students.letterptr = new char[new_size] ;

    delete[] students.scoreptr ;
    students.scoreptr = pTempGS ;
    pTempGS = nullptr ;

    cout << "New left over value's in dynamic array: \n" ;
    students.size = new_size ;
    print_grades(students) ;

    return students ; 

}
grade array_delete_selected( int& new_size, grade students) {
    
    int* pTempGS = new int[new_size] ;
     

    int add_this, amount, new_numbers ;
    cout << "Arrays current values:\n" ;
    print_grades(students) ;

    cout << "\nHow many numbers do you want to keep from the previous array? " ;
    // cin >> amount ;
    amount = input_validation( 0, students.size) ; 


    for(int i = 0 ; i < amount ; i++){      // Adds over numbers of select index's
        cout << "\nWhat index would you like to add over to the new array from the old one? " ;
        // cin >> add_this ; 
        // add_this -= 1 ;
        add_this = input_validation( students.size) ; 
       
        pTempGS[i] =  students.scoreptr[add_this] ;
    }
    cout << "\nYou've kept these values:\n" ;
    for(int i = 0; i < amount; i++){        // Displays values transfered over from old array to new one
        cout <<  pTempGS[i] << " " ;
    }
    cout << endl ; 
    new_numbers = new_size - amount ; 
    if(new_numbers > 0){                    // checks to see if youve transfered over all numbers or if theres empty ones too 
        for(int i = amount ; i < new_size ; i++){
            cout << "\nEnter new value to be added to index " << i << ": " ;
            // cin >> add_this ;
            add_this = input_validation( 0, 100, "ERROR: ENTER A VALID NUMBER BETWEEN 0 AND 100") ;
            pTempGS[i] = add_this ; 
        }
    }

    delete[] students.letterptr ;
    students.letterptr = nullptr ; 
    students.letterptr = new char[new_size] ;

    delete[] students.scoreptr ;
    students.scoreptr = pTempGS ;
    pTempGS = nullptr ;

    cout << "New value's in dynamic array: \n" ;
  
    students.size = new_size ;
    print_grades(students) ; 
    return students ; 
    
}
// Specification C3 - Letter Grades
void print_grades(grade students) {
    const int red = 31 ;
    const int green = 32 ;
    const int yellow = 33 ;
    const int blue = 34 ;
    colortext  Red;
    Red.setcolor(red); 

    colortext  Yellow;
    Yellow.setcolor(yellow); 

    colortext  Green;
    Green.setcolor(green);

    colortext  Blue;
    Blue.setcolor(blue);
    if(students.size == 0){
        cout << "EMPTY\n" ;
    }
    else{
    for(int i = 0; i < students.size ; i++ ){
            if( students.scoreptr[i] >= 90){
                students.letterptr[i] = 'A' ;
                cout << i+1 << ": " << students.scoreptr[i] << "/"  << Green.print('A') << endl ;    
            }
            else if( students.scoreptr[i] >= 80 &&  students.scoreptr[i] <= 89){
                students.letterptr[i] = 'B' ; 
                cout << i+1 << ": " << students.scoreptr[i] << "/"  << Blue.print('B') << endl ;
            }
            else if( students.scoreptr[i] >= 70 &&  students.scoreptr[i] <= 79){
                students.letterptr[i] = 'C' ; 
                cout << i+1 << ": " << students.scoreptr[i] << "/"  << Yellow.print('C') << endl ;
            }
            else if(students.scoreptr[i] >= 60 &&  students.scoreptr[i] <= 69){
                students.letterptr[i] = 'D' ; 
                cout << i+1 << ": " << students.scoreptr[i] << "/"  << Yellow.print('D') << endl ;
            }
            else{ 
                // Specification B4 - Highlight Failing Grades
                students.letterptr[i] = 'F' ;
                cout << i+1 << ": " << students.scoreptr[i] << "/"  << Red.print('F') << endl ;
            }    
        }
    }
}
// Specification C4 - Compute GPA
void Print_GPA(grade students){
    
    for(int i = 0; i < students.size; i++){
        students.average_score += students.scoreptr[i] ;
    }
    students.average_score = students.average_score / students.size ; 
    cout << "Average score: " << students.average_score << endl ;
    if(students.average_score >= 90){
        students.GPA = 4.0 ;
    }
    else if( students.average_score >= 80){
        students.GPA = 3.0 ;
    }
    else if(students.average_score >= 70){
        students.GPA = 2.0 ; 
    }
    else if(students.average_score >= 60){
        students.GPA = 1.0 ;
    }
    cout << "Student " << students.ID << " GPA: " << students.GPA << endl ; 
}


// Specification A4 - Unit Test
void unitTest(){
    Date Bday;
    Date start ;
    Bday.componentTest();
    start.componentTest() ; 
}
// Specification C1 - Program Greeting Function 
void ProgramGreeting(string str, int m, int d, int y) {
    cout << "\nHello Professor Fowler, welcome to my AWESOME " << str << m << "/" << d << "/" << y << endl ;
}

void ProgramEnding(string  str) { 
    cout << "The code is all done!!!! GOOD JOB\n" << str << "\n\n" ;
}

int case_add_input_validation(int& add_to_size, int& new_size, grade students) {
    cout << "how many numbers do you wanna add? " ;
    cin >> add_to_size ; 
    while(!cin){        // input validation to make sure input meets specific criteria
            cin.clear() ; 
            cin.ignore(100, '\n') ; 
            
                cout << "ERROR: ENTER A VALID INTEGER" << endl ;
                cin.clear() ;
                cin >> add_to_size ;
                if(cin ){
                    break ;
                }
            
        }
    new_size = students.size + add_to_size ;

    return new_size ; 
}
int case_minus_input_validation(int& add_to_size, int& new_size, grade students) {
    cout << "how many numbers do you wanna subtract? " ;
    cin >> add_to_size ; 
    while(!cin || add_to_size > students.size){        // input validation to make sure input meets specific criteria
            cin.clear() ; 
            cin.ignore(100, '\n') ; 
            
                cout << "ERROR: ENTER A VALID INTEGER LESS THAN OR EQUAL TO " << students.size << endl ;
                cin.clear() ;
                cin >> add_to_size ;
                if(cin ){
                    break ;
                }
            
        }
    new_size = students.size - add_to_size ;

    return new_size ; 
}

int input_validation( int hi) { // this function is just for what index to add over from previous array 
    int add_this ;
 
    cin >> add_this ;
    add_this -= 1 ;
    while(!cin || add_this > hi-1 || add_this < 0){    // input validation to make sure input meets specific criteria
            cin.clear() ; 
            cin.ignore(100, '\n') ; 
            
                cout << "ERROR: ENTER A VALID NUMBER BETWEEN 1 AND " << hi << endl ;
                cin.clear() ;
                cin >> add_this ;
                add_this -= 1 ; 
                if(cin && add_this < hi){
                    break ;
                }
        }
        return add_this ;  
}


int input_validation( int lo, int hi) {  // This function asks how many numbers do you want to keep from the previous array
    int amount ;
 
    cin >> amount ;
    while(!cin || amount > hi || amount < lo){        // input validation to make sure input meets specific criteria
            cin.clear() ; 
            cin.ignore(100, '\n') ; 
            
                cout << "ERROR: ENTER A VALID NUMBER BETWEEN " << lo << " AND " << hi << endl ;
                cin.clear() ;
                cin >> amount ;
                if(cin && amount < hi && amount > lo){
                    break ;
                }
            
        }
    return amount ;
}
int input_validation( int lo, int hi, string prompt) { // checks that the value you want to add to the array is within the limits 
    int variable ;
 
    cin >> variable ; 
    while(!cin || variable > hi || variable < lo){        // input validation to make sure input meets specific criteria
            cin.clear() ; 
            cin.ignore(100, '\n') ; 
            
                cout << prompt << endl ;
                cin.clear() ;
                cin >> variable ;
                if(cin && variable < hi && variable > lo){
                    break ;
                }
            
        }
    return variable ; 
}



