
// Specification B2 - Source File Header
// Sadam Rashid
// PIG.CPP
// Professor Caleb fowler, CISP 400
// 01/15/2023


#include <iostream>
#include <string>
using namespace std ;


void ProgramGreeting(string, int, int, int);
void ProgramEnding(string );

int randomnumber() ;
int ai_play_randomnumber() ;
void turnmenu(int& , int& , int& , int& , string& , bool& ) ;
int ai_play(int& , int& ) ;
int D6(int , int ) ;
void high_score_check(int&, int* ) ;
void winner_check(int* ,int&, int&, int&, int&, string&, bool&) ;
void play_again(int*, int&, int&, int&, int&, int&, string&, string&, bool&) ;


int main() {
// Specification C4 - ProgramGreeting
ProgramGreeting("\nPIG program\nTodays Date: ", 1, 15, 2023);

// program starts  here
int player_temp = 0 ;
int player_perm = 0 ;
int computer_temp = 0 ; 
int computer_perm = 0 ;
int winner_score ;
bool winner_bool = true ;
string player_name ;

// Specification C1 - Fixed Seed
// srand(6) ;
    srand(time(0)) ;

// Specification C2 - Student Name

cout << "Enter your full name: " ;
getline( cin, player_name) ;


cout << "Your name is: " << player_name << endl ;

        // this part of the code is ot decide who will play first, if the odd numbers are selected
        // then the player will go first. If they are even numbers then the AI will go first. 
int play_first ;
play_first = randomnumber() + randomnumber() + randomnumber() ;
cout << "\n this is the number that came out for who will play first: " << play_first ; 
if(play_first >= 6 && play_first <= 10 ){
    cout << "\nYou go first!\n" ; 
    turnmenu(player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool) ;
}
int* ptr_high_score = new int ;
do{
// randomnumber() ;

ai_play(computer_temp , computer_perm) ; 
turnmenu(player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool) ;
winner_check( ptr_high_score,player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool) ;

}
while(winner_bool == true) ;

// Dont forget to call the program ending in here
ProgramEnding("Have a nice day" ) ;

delete ptr_high_score ; 

}


void ProgramGreeting(string str, int m, int d, int y) {

cout << "\n\n" << "Hello Professor Fowler, welcome to my AWESOME " << str << m << "/" << d << "/" << y << endl ;
}

void ProgramEnding(string  str) { 
cout << "The code is all done!!!! GOOD JOB\n" << str << "\n\n" ;
}

// Specification A2 - RandomNumber() function 
// Specification A3 - Protect RandomNumber() input
int randomnumber(){
    int x  ;

    x = (1 + (rand() % 6)) ;
    // cout << " Value placed this time: " << x  ;
return x ;
}

// Specification A1 - D6() function 
// This function is not being used
int D6(int a, int b){
     int y  ;

    y = (a + (rand() % b)) ;
    // cout << " Value placed this time: " << x  ;
return y ;
}


int ai_play_randomnumber(){
    int x  ;

    x = (1 + (rand() % 6)) ;
    // cout << " Value rolled this time: " << x  ;

return x ;
}
void turnmenu(int& player_temp, int& player_perm, int& computer_temp, int& computer_perm, string& player_name, bool& winner_bool){
  
    // Specification C3 - Numeric Menu
    cout << "\nWhat would you like to do?\n" ;
    cout << "1. Roll\n" ;
    cout << "2. Hold\n" ;
    cout << "3. Show Scores\n" ;
    cout << "4. Rules\n" ; 
    cout << "5. Quit\n" ;

    char choice ;
    cin >> choice ;
    int this_roll = randomnumber() ;
    switch(choice) {
        case '1' :    // Roll
        player_temp = player_temp + this_roll ;
        // Specification B1 - Display Turn Stats ---> jump to case 3 to display all game stats.
        if(this_roll == 1){
            player_temp = 0 ;   // this will clear all temp points if a 1 is rolled and will notify player. 
            cout << "You rolled a " << this_roll << ". You lost your temporary points!\n" ;
            break ;
        }else{cout << "\nYou rolled a " << this_roll << endl ; 
        cout << "Your score is: " << player_temp << endl ;
            turnmenu(player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool); 
        }
            break ;

        case '2':   
                if(player_temp == 0){
                    cout << "\nWhy would you wanna hold when you dont have any points bro?" << endl ;
                    cout << "Go again." << endl ;
                    turnmenu(player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool); 
                }
                // Hold
                else{
                    player_perm = player_temp + player_perm ;
                player_temp = 0 ;
                }
                // cout << player_name <<  "'s Permenant score is: " << player_perm << endl ; 
            break ;

        case '3' :    // Show Scores
                cout <<  player_name <<  "'s temp score: " << player_temp << "\nComputer temp score: " << computer_temp << endl << endl ;
                cout <<  player_name << "'s perm score: " << player_perm << "\nCompter perm score: " <<  computer_perm << endl ;
                turnmenu(player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool) ;
            break ;

        case '4' : cout << "\nThe rules are as follows:\nYou must roll the dice and hold the points you have. If you choose to hold, your points\n" ;
                   cout << "will be added to your permanent score. If you roll a 1, \nand dont hold your points, you will lose all unheld points." ;
                   cout << "\nBe aware, you may lose all your points if you dont hold!\nFirst player to a 100 wins.\n" ;
                   turnmenu(player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool) ;
            break ;

        case '5' :    // quit
                winner_bool = false ;
                cout << player_name << "'s total score: " << player_perm << endl ;
                cout << "\nCompter total score: " <<  computer_perm << endl ;
            break ;
            
            // Specification A4 - Bulletproof Menu  
        default : cout << "\nERROR: Enter a Valid Input!" << endl ;
                    turnmenu(player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool) ;
    }
     
}
int ai_play(int& computer_temp, int& computer_perm){
    
   int i = ai_play_randomnumber() ;
   int choice ;
    if(computer_temp != 0 ){
        choice = 1 ;
    
        if(i == 4 || i == 5){
        choice = 2 ;
        }
    }
    else{choice = 1 ;} 
    
    int b ;
    b = randomnumber() ;
    // cout << "\nAI Rolled = " << b << endl ;
    // cout << "AI ChOICE: " << choice << endl ; 
     switch(choice) {
        case 1 : // Roll 
        computer_temp = computer_temp + b ;
        if(b == 1){
            cout << "\nThe AI rolled a " << b << ". It lost its temporary points.\n" ; 
            computer_temp = 0 ;
            break ;
        }
        cout << "AI rolled a " << b << endl ; 
        b = 0 ;
        ai_play(computer_temp , computer_perm) ; 
        
        break ;

        case 2: // Hold
        computer_perm = computer_perm + computer_temp ;
        computer_temp = 0 ;
        cout << "computer permanent score is: " << computer_perm << endl ;
    
        break ;

    
    }

return randomnumber() ;
}
// Specification B3 - hiScore on Heap
void high_score_check(int& winner_score, int* ptr_high_score){

    if(winner_score > *ptr_high_score){
        ptr_high_score = nullptr ;
        ptr_high_score = new int ;
        *ptr_high_score = winner_score ;  
    }
    // if(ptr_high_score){
    //     cout << "\nThe pointer is working.\n" ;
    // } else{cout << "\nPointer is not working\n" ;}
    

    // Specification B4 – Display hiScore
    cout << "\nHIGH SCORE: " << *ptr_high_score << endl ; 

}

void winner_check(int* ptr_high_score,int& player_temp, int& player_perm, int& computer_temp, int& computer_perm, string& player_name, bool& winner_bool){
    if(player_perm >= 10 || computer_perm >= 10){
    // This will figure out who won to display their name as the 
    // winner when game ends and prompted to play again or not. 
    string winner ;
    int winner_score ;
    
    if(player_perm > computer_perm){
         winner = player_name ;
         winner_score = player_perm ;
         
    }else{
         winner = "the Computer" ;
         winner_score = computer_perm ;
          
        }
    play_again(ptr_high_score, winner_score, player_temp, player_perm, computer_temp, computer_perm, player_name, winner, winner_bool) ;
    }
}
void play_again(int* ptr_high_score, int& winner_score, int& player_temp, int& player_perm, int& computer_temp, int& computer_perm, string& player_name, string& winner, bool& winner_bool) {
    high_score_check( winner_score, ptr_high_score) ;
    cout << "\nGAME OVER\nThe winner was " << winner << ", with a score of: " << winner_score << endl;
    // high_score_check(winner_score, ptr_high_score) ;
    cout << "Would you like to play again? (y/n) " ;
        char play_again ;
        cin >> play_again ;
        switch(play_again){
            case 'y' : 
                player_temp = 0 ;
                player_perm = 0 ;
                computer_temp = 0 ;
                computer_perm = 0 ;
                turnmenu(player_temp, player_perm, computer_temp, computer_perm, player_name, winner_bool);

                break ; 
            case 'n' : winner_bool = false ;
                break ; 
            
            default : 
            cout << "\nERROR: INCORRECT INPUT. TRY AGAIN "; 
            cin >> play_again ; 
                   
        }
}
