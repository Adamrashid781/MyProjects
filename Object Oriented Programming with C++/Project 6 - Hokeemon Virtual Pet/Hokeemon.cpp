
// Sadam Rashid
// Hokeemon.cpp 
// Professor Fowler
// 04/10/2023

#include <iostream>
#include <string>
#include <iomanip> 
using namespace std ; 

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
string critterNameCheck(); 
class InVal {
public: 
    // Specification C3 - Validate Input
    static char checkMenu() ; 
};

char InVal::checkMenu(){
    char thisInput ; 
    cin >> thisInput ; 
    // cout << thisInput << endl ; 
    thisInput = toupper(thisInput) ; 
    // cout << thisInput << endl ; 
    while(!cin && (thisInput != 'L' || thisInput != 'F' || thisInput != 'P' || thisInput != 'Q'|| thisInput != 'M') ){
        cin.clear() ;
        cin.ignore(250, '\n') ; 
        cout << "ERROR: Enter a valid letter from the menu (A/a, D/d, E/e, P/p, Q/q)\n" ; 
        cin >> thisInput ; 
        thisInput = toupper(thisInput) ; 
        if(cin && (thisInput == 'L' || thisInput == 'F' || thisInput == 'P' || thisInput == 'Q'|| thisInput == 'M') ) break ; 
    }
    cin.clear() ;
    cin.ignore(100, '\n') ;
    return thisInput ; 
}


// to use a virtual method, use "virtual" before the type identifier
// And virtual sets the method in the child class to be the one being activated/triggered
// rather than the defualt parent class

// mommy class 
// Specification C2 - Creature class
class Znoobi {
    friend ostream& operator << (ostream& out, const Znoobi& c);
    // friend ostream& operator= (const Znoobi& c) ; 
public: 
    bool isAlive = true ;  
    // Specification A1 - Critter Name
    string critterName ; 
    int hunger = 0 ;    // increase by 1, reduce by 3-6
    int boredom = 0 ;   // increase by 1, reduce by 4-8
    int kindness = 10 ; 
    int love = 10 ;
    Znoobi(){
        hunger = Znoobi::randNo(0, 5) ; 
        boredom = Znoobi::randNo(0, 5) ;  
    }
    // Specification A2 - Copy Constructor 
    // This is just a generaric shallow copy, i did not need a deep copy because all of my child classes inherit variables from the parent class
    // im using this copy constructor inside the unitTest
    Znoobi(const Znoobi &first){
        hunger = first.hunger ; 
        boredom = first.boredom ; 
    }
    static int randNo(int, int); // A/B to make it dynamic
    
    
    // Specification C1 - PassTime()
    // Specification B2 - Virtual Class Creature
    virtual void passTime() = 0 ; 

    // Specification B3 - Overload Assignment Operator
    void operator== ( const Znoobi& c){
        critterName = c.critterName ; 
        hunger = c.hunger ; 
        boredom = c.boredom ; 
    }    

    // Specification B4 - Overload + Operator 
    void operator+(const Znoobi& c){
        critterName = c.critterName ;
        hunger =  c.hunger + hunger ;
        cout << hunger << endl ; 
        boredom =  c.boredom + boredom ; 
        cout << boredom << endl ; 
    }
}; 
int Znoobi::randNo(int a, int b){
    srand(time(nullptr)) ;
    int x  ;
    x = (a + (rand() % b)) ;
return x ;
}
// Specification C4 - Overload «
ostream& operator << (ostream& out, const Znoobi& c) {
if(c.isAlive == true){
    out << "\nName:     " << c.critterName << endl ; 
    out <<   "Hunger:   " << c.hunger << endl ;  
    out <<   "Boredom:  " << c.boredom << endl ;
    out <<   "Kindness: " << c.kindness << endl ; 
    out <<   "Love:     " << c.love << endl ; 
}
else{ cout << c.critterName << " Is dead... move on with your life.\nYou should've been a better parent.\n" ;}
return out;
}



// child class 
// Specification B1 - Child Class
class Kiddo :  public Znoobi {
public: 
    bool isBorn = false ; 
     
    Kiddo() {
        hunger = randNo(0, 5) ; 
        boredom = randNo(0, 5) ;   
    }
    virtual void passTime() {
        hunger -= 1 ; 
        boredom += 1 ; 
    }
     
} ;

// Specification A3 - Second Child Class (Use this in the unit testing as well)
class Kiddo2 : public Znoobi {
public: 
    bool isBorn = false ; 

    Kiddo2(){
        hunger = randNo(0, 5) ; 
        boredom = randNo(0, 5) ; 
    }
    virtual void passTime(){
        hunger -= 1 ; 
        boredom -= 1 ; 
    }
};


void ProgramGreeting(string);
void ProgramEnding(string );
void unitTest();
void whosSelected(Kiddo&, Kiddo& , int ) ; // parent obj, child obj, what variables to change (1 = hunger, 2 = boredome)
void lifeCheck(Kiddo&, Kiddo& );
void Lambda(string ) ;  

int main(){
    unitTest() ; 
    ProgramGreeting("\nHOKEEMON program\nTodays Date: ");

    
    Kiddo parent, kid ; 
    // parent1.critterName = critterNameCheck() ;
    cout << "Enter your Critters name: " ; 
    parent.critterName = critterNameCheck() ; 

    char option, selection ; 
    bool keepGoing = true ;
    do{
        cout << "\nWhat would you like to do with your critters: " ; 

        // Specification C1 - Alpha Menu
        cout << "\n<L>isten\n<P>lay \n<F>eed \n<M>ake a baby\n<Q>uit Program\t" ; 
                 // Input validation method 
        option = InVal::checkMenu() ; 
        switch(option){
            case 'L' :   // cout << "Case Listen is firing" << endl ;
                        
                        cout << parent << endl ; 
                        if(kid.isBorn == true) cout << kid << endl ;                        
                break ; 
            
            case 'P' :  
                        
                        whosSelected(parent, kid, 2) ;
                        // cout << "Case Play is firing" << endl ;                       
                break ; 
            
            case 'F' :  
                        
                        whosSelected(parent, kid, 1) ;

                        // cout << "Case Feed is firing" << endl ;                        
                break ;

            case 'M' :  
                        parent.passTime(); 
                        kid.isBorn = true ; 
                        cout << "MOMMY IS MAKING A BABY... CLOSE YOUR EYES...\n" ; 
                        cout  << "...\n9.5 months later\n...\nA new baby is born, give it a name: "  ;
                        kid.critterName = critterNameCheck() ; 
                        // cout << "Case Make a Baby is firing" << endl ;                       
                break ;  
            
            case 'Q' :  
                        // cout << "Case quit is firing" << endl ;
                        keepGoing = false ;                        
                break ; 
        }
    }while(keepGoing) ;

    ProgramEnding("Have a nice day" );

// end of Main
}   

string critterNameCheck(){
    string tempname ; 
    getline(cin, tempname ) ; 

  return tempname ;
}

void ProgramGreeting(string str) {
    cout << "\n\n" << "Hello Professor Fowler, welcome to my AWESOME " << str  ;
    Date Pg ; 
    Pg.PrintDate() ; 
    cout << endl  ; 
}

void ProgramEnding(string  str) { 
    cout << "The code is all done!!!! GOOD JOB\n" << str << "\n\n" ;
}


void whosSelected( Kiddo& parent, Kiddo& kid, int x){
    char selection ;  

        parent.passTime() ; 
        if(parent.isAlive == true && kid.isAlive == true){
            cout << "This is working" << endl ; 
            if(kid.isBorn == true){
            kid.passTime() ;  
                if(x == 1){
                    cout << "Which critter would you like to feed? (1/2)\n" ;
                    cout << "1. " << parent.critterName << endl ; 
                    cout << "2. " << kid.critterName << endl ; 
                    cin >> selection ; 

                        while(!cin && (selection != '1' || selection != '2')){
                            cout << "ERROR: Enter a correct number... (1/2) " ; 
                            cin.clear() ;
                            cin.ignore(250, '\n') ;
                            cin >> selection ; 

                            if(cin && (selection == '1' || selection == '2')) break ; 
                        }
                    if(selection == '1') parent.hunger += Znoobi::randNo(3, 6) ; 
                    if(selection == '2') kid.hunger += Znoobi::randNo(3, 6) ; 
                }

                if(x == 2){
                    cout << "Which critter would you like to play with? (1/2)\n" ;
                    cout << "1. " << parent.critterName << endl ; 
                    cout << "2. " << kid.critterName << endl ; 
                    cin >> selection ; 

                        while(!cin && (selection != '1' || selection != '2')){
                            cout << "ERROR: Enter a correct number... (1/2) " ; 
                            cin.clear() ;
                            cin.ignore(250, '\n') ;
                            cin >> selection ; 

                            if(cin && (selection == '1' || selection == '2')) break ; 
                        }
                    if(selection == '1') parent.boredom -= Znoobi::randNo(0, 3) ; 
                    if(selection == '2') kid.boredom -= Znoobi::randNo(0, 3) ; 
                }
            }
            else{
                if(x == 1) parent.hunger += Znoobi::randNo(3, 6) ;
                if(x == 2){ parent.boredom -= Znoobi::randNo(1, 3) ;
                    if(parent.boredom < 0) parent.boredom = 0 ;  
                }
            } 
        }
        if(x == 1 && kid.isAlive == false && parent.isAlive == true){
            parent.hunger += Znoobi::randNo(3, 6) ;
        }
        if(x == 1 && kid.isAlive == true && parent.isAlive == false){
            kid.hunger += Znoobi::randNo(3, 6) ;
        }
        if(x == 2 && kid.isAlive == false && parent.isAlive == true){
            parent.boredom -= Znoobi::randNo(3, 6) ;
            if(parent.boredom < 0) parent.boredom = 0 ; 
        }
        if(x == 2 && kid.isAlive == true && parent.isAlive == false){
            kid.boredom -= Znoobi::randNo(3, 6) ;
            if(kid.boredom < 0) kid.boredom = 0 ; 
        }
    
}

void lifeCheck(Kiddo& parent , Kiddo& kid){
    if(parent.hunger <= 0){
        parent.isAlive = false ; 
        cout << "\nOh no... " << parent.critterName << " has just died!" ;
    }
    if(kid.hunger <= 0){
        kid.isAlive = false ; 
        cout << "\nOh no... " << kid.critterName << " has just died!" ;
    }
    if(parent.boredom >= 20){
        parent.isAlive = false ; 
        cout << "\nOh no... " << parent.critterName << " has died from boredom!" ; 
    }
    if(kid.boredom >= 20){
        kid.isAlive = false ; 
        cout << "\nOh no... " << kid.critterName << " has died from boredom!" ; 
    }
}

void unitTest(){
    // Lambda("THIS IS SHIT") ; 
    Kiddo child1, child2(child1), child3 ;  
    child1.boredom = -99 ; 
    child1.hunger = -99 ; 
    child1.critterName = "TEST SUCKA KID" ; 
    child3 + child1 ; 
    child2 = child3  ;  

    if(child2.critterName == "TEST SUCKA KID" ){
        cout << "\nchild2 CritterName PASSED" ; 
    }else(cout << "\nchild2 CritterName FAILED") ;
    if(child2.boredom == -99 ){
        cout << "\nchild2 Boredom PASSED" ; 
    }else(cout << "\nchild2 Boredom FAILED") ;
    if(child2.hunger == -99 ){
        cout << "\nchild2 Hunger PASSED" ; 
    }else(cout << "\nchild2 Hunger FAILED") ;

    if(child3.critterName == "TEST SUCKA KID" ){
        cout << "\n\nchild3 CritterName PASSED" ; 
    }else(cout << "\nchild3 CritterName FAILED") ;
    if(child3.boredom == -99 ){
        cout << "\nchild3 Boredom PASSED" ; 
    }else(cout << "\nchild3 Boredom FAILED") ;
    if(child3.hunger == -99 ){
        cout << "\nchild3 Hunger PASSED" ; 
    }else(cout << "\nchild3 Hunger FAILED") ;

}

// Specification A4 - Write a Lambda 
// void Lambda(string x){
    
//     // auto WhatsHappening = [&](string x) -> string { return x; };
//     // string result = WhatsHappening(x); // call the lambda function and store the result
//     // cout << result << endl; // print the result

//     string y = "!!!!";
//     auto lambda = [](string x) -> string {return y + x;};
//     cout << lambda(x);

// }
// void Lambda(string x){
//   string y = "!!!!";
//   auto lambda = [&] (string x) -> string {return y + x;};
//   cout << lambda(x);
// }

