// Sadam Rashid
// TIC TAC TOE
// Professor Caleb fowler, CISP 360
// 11/27/2022


#include <iostream>
#include <string>
#include <ctime>
// #include <cstdlib>
using namespace std ;


void ProgramGreeting(string, int, int, int);
void ProgramEnding(string );
bool randomizer() ;
void userinput();
void displayboard(int array[], char array1[]) ;
void game();
void gamemenu() ;
void gamerules() ;

int main() {

// write the program name and todays date below here in the program greeting
ProgramGreeting("\nTic Tac Toe program\nTodays Date: ", 11, 27, 2022);
 
gamemenu() ;

}

// Specification C1 - Random Start
bool randomizer(){
    srand(time(0));
    bool playerfirstmove ;
    int player ;
    for(int x=0;x<1;x++){
      player = (1 + (rand() % 2)) ; 
    }

     if(player == 1){
        cout << "You will go first.\n" ;
        playerfirstmove = true ;

     }
     else if(player == 2){
        cout << "Computer will go first.\n" ;
        playerfirstmove = false ;
     }
     return playerfirstmove ;
}

void gamemenu(){
    // // Specification A3 - Array Data Type
    // int position[] = {1, 2, 3, 4, 5, 6, 7, 8, 9 } ;
    // char value[] = { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '} ; 
    // string value[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9"} ; 
     bool gameloop = true ; 
    int choice ;
    cout << "You will now play Tic Tac Toe\n" ;
    cout << "1. How to play\n" ;
    cout << "2. Start Game\n" ;
    cout << "3. Quit\n" ;

    cin >> choice ; 

    while(choice < 0 && choice > 3){

        cout << "INCORRECT INPUT. Enter a number between 1 and 3.\n " ;
    }
    // Specification B1 - Start Menu
    switch(choice){
        case 1 : gamerules() ;
                gamemenu() ;
            break ; 
        case 2 :  game() ;
                
            break ;
        
        case 3 :  ProgramEnding("Have a nice day" ); 
                break ;
        // Specification B2 - Valid Menu Choices
        default : cout << "Wrong input buddy???\n\n" ;
                 gamemenu() ;
   
    }
}
void gamerules() {
     cout <<  "The game is played on a grid that's 3 squares by 3 squares. You are X, the computer is O.\n" ;
     cout << "The first player to get 3 of her marks in a row (up, down, across, or diagonally) is the winner.\n" ;
     cout << "When all 9 squares are full, the game is over.\n"; 
     cout << "Input the number of the corresponding position you'd like to place your X. " ;

}
void displayboard(int pos[9], char val[9]){
      // Specification C2 - Simple Display
            for(int i = 0; i < 3; i++) {
                for(int j = 0; j < 3; j++) {
                    int varposition = pos[j] + (3 * i) ;
                    cout << val[varposition]   ;
    
                    if(j < 2){
                        cout << " | " ; 
                    }
                }
                if(i < 2){
                    cout << endl << "--|---|--" ;
                }
        cout << endl;
    }    

}

void game(){
    bool playermove = randomizer() ;
    bool playerwin = false;
    bool computerwin = false;
    bool draw = false;


    // Specification A3 - Array Data Type
    int pos[] = {1, 2, 3, 4, 5, 6, 7, 8, 9 } ;
    char val[] = { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '} ; 
    
  
    int search ; 
   
    bool keeprunning ;

    if(playermove == false){
    val[5] = 'O' ;
    }
    displayboard( pos,  val) ;

    // DO WHile loop for player and computer move
    // Specification A1 - Main Game Loop
    do{
        
        cout << "Enter the number of the postion you would like to put a X.\n" ;
        cin >> search ; 
    
    
        for(int i = 0; i < 9 ; i++){// takes player move and puts it into array
             // cout << "Items in the array " << array[i] << endl ;
       
            // Specification B3 – Valid Move
             if(search == pos[i] ){
                if(val[search] == 'X' || val[search] == 'O'){ 
                    cout << "\nError: Invalid input. Please type in the number of an empty box.\n" ;
                    cin >> search ; 
                } 
                else {
                    val[search] = 'X' ;
                    cout << "\nAn X has been inputed " << endl ;
                }
             }
        }
        
        displayboard(pos, val) ;    //check if player has won
    if (val[1] == 'X' && val[2] == 'X' && val[3] == 'X')  {playerwin = true; continue;}
    if (val[4] == 'X' && val[5] == 'X' && val[6] == 'X')  {playerwin = true; continue;}
    if (val[7] == 'X' && val[8] == 'X' && val[9] == 'X')  {playerwin = true; continue;}
    if (val[1] == 'X' && val[4] == 'X' && val[7] == 'X')  {playerwin = true; continue;}
    if (val[2] == 'X' && val[5] == 'X' && val[8] == 'X')  {playerwin = true; continue;}
    if (val[3] == 'X' && val[6] == 'X' && val[9] == 'X')  {playerwin = true; continue;}
    if (val[1] == 'X' && val[5] == 'X' && val[9] == 'X')  {playerwin = true; continue;}
    if (val[3] == 'X' && val[5] == 'X' && val[7] == 'X')  {playerwin = true; continue;}

    //check if tie
    if (val[0] != ' ' && val[1] != ' ' && val[2] != ' ' && val[3] != ' ' && val[4] != ' ' && val[5] != ' ' && val[6] != ' ' && val[7] != ' ' && val[8] != ' ')  {
        draw = true; continue;}
       
     
    // Specification C3 - AI               
    // For computer move
    int computer ;
    bool compkeeprunning = true ;
    while(compkeeprunning == true){
      computer = (1 + (rand() % 9)) ; 
      
        if(val[computer] != 'X' && val[computer] != 'O' ){
            val[computer] = 'O' ;
            compkeeprunning = false ;
            cout << "\nComputer making move" << endl ;
             
        }
    }
        displayboard(pos, val) ;
    //check if computer has won
    if (val[1] == 'O' && val[2] == 'O' && val[3] == 'O')  {computerwin = true; continue;}
    if (val[4] == 'O' && val[5] == 'O' && val[6] == 'O')  {computerwin = true; continue;}
    if (val[7] == 'O' && val[8] == 'O' && val[9] == 'O')  {computerwin = true; continue;}
    if (val[1] == 'O' && val[4] == 'O' && val[7] == 'O')  {computerwin = true; continue;}
    if (val[2] == 'O' && val[5] == 'O' && val[8] == 'O')  {computerwin = true; continue;}
    if (val[3] == 'O' && val[6] == 'O' && val[9] == 'O')  {computerwin = true; continue;}
    if (val[1] == 'O' && val[5] == 'O' && val[9] == 'O')  {computerwin = true; continue;}
    if (val[3] == 'O' && val[5] == 'O' && val[7] == 'O')  {computerwin = true; continue;}
    //check if tie
    if (val[0] != ' ' && val[1] != ' ' && val[2] != ' ' && val[3] != ' ' && val[4] != ' ' && val[5] != ' ' && val[6] != ' ' && val[7] != ' ' && val[8] != ' ')  {
        draw = true; continue;}
        
    
    }
 while(playerwin == false && computerwin == false && draw == false ) ;

 if(playerwin == true){
    cout << "\n Congradulations! You have won againts the computer!\nWanna play again? (y/n) " ;
 }
 if(computerwin == true){
    cout << "\nSorry, you lost to the computer.\nWanna play again? (y/n) " ;
 }
 if(draw == true){
    cout << "\nGame Draw.\nWanna play again? (y/n) " ;
 }
// Specification A2 - Simple Prompt
char playagain ;
cin >> playagain ;
while(playagain != 'y'){
    if(playagain != 'n'){
        cout << "Error: Invalid Entry. Try again bro: " ;
    }
    else{
    ProgramEnding("Have a nice day" ) ;
    break ; 
    }
}
if(playagain == 'y' ){
    game();  
}


}

void ProgramGreeting(string str, int m, int d, int y) {

cout << "\n\n" << "Hello Professor Fowler, welcome to my AWESOME " << str << m << "/" << d << "/" << y << endl ;
}

void ProgramEnding(string  str) { 
cout << "The Program quit!!!! GOOD JOB\n" << str << "\n\n" ;

}













/*
Create an empty Tic_Tac_Toe gamedisplayboard
Display the Game Instructions
Determine who goes first
Display the displayboard
While nobody has won and it’s not a tie
If it’s the human’s turn
Get the human’s move
Update the displayboard with the human’s move
Otherwise
Calculate the computer’s move
Update the displayboard with the computer’s move
Display the displayboard
Switch turns
Congratulate the winner or declare a tie
*/