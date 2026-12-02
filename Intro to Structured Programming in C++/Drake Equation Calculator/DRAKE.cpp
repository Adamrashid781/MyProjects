// Drake Equation
// Sadam Rashid, CISP 360
// 09-15-2022

// HELLO PROFESSOR. I TRIED FOLLOWING THE ORDER OF SPECIFICATONS GOING FROM C-A
// BUT THEN AS I GOT TO THE END OF THE PAPER DETAILIONG THE ORDER, I SAW THAT YOU
// HAD YOUR CODE IN A SPECIFIC ORDER. SO IM DOING MY BEST TO FOLLOW THAT LAST ORDER
// YOU USED.

#include <iostream>
#include <string>
using namespace std ;


void ProgramGreeting(string, int, int, int);
void ProgramEnding(string );
//void displayvalue(float);


int main() {

// program starts here

 void displayvalue(string, float);
//  void displayvalue(int);

// twice =  double of total
// half = half of total
// Equation values will be set to = total; 
// total = RateofStarCreation * PerStarWithPlanet * NumofPlanetstoSupportLife
// * PerDevLife * PerDevInteliLife * PerAbletoCommunicate * ExpectedLifetime

float  twice, half, total, PerStarWithPlanet, NumofPlanetstoSupportLife ;
float PerDevLife, PerDevInteliLife, PerAbletoCommunicate ;
int RateofStarCreation, ExpectedLifetime ;
string ending ;

// Specification C2- Variable declaration 
RateofStarCreation =          7 ;
PerStarWithPlanet =          .4 ;
NumofPlanetstoSupportLife = .9 ;
PerDevLife =                .13 ; 
PerDevInteliLife =           .5 ;
PerAbletoCommunicate =      .8 ;
ExpectedLifetime =         10000 ;

// program greeting C3
ProgramGreeting("\nDrake Equation. Todays date is ", 9, 15, 2022);






// Specification B1 - Calculation is below

    total = RateofStarCreation * PerStarWithPlanet * NumofPlanetstoSupportLife * PerDevLife * PerDevInteliLife * PerAbletoCommunicate * ExpectedLifetime ;

// Specification C1 - Program Output
    cout << "\nThe total estimated number of intelligent cililizations in the known universe is;\n" << total << endl ;

//Specification B2 - Double Output and Heading

    twice = 2 * total ;
    cout << "\nOUTPUT DOUBLED\n" << "=============\n" << twice << endl;

// Specification B3 - Half Output

    half = total/2 ;
    cout << "\nOUTPUT HALVED\n" << "=============\n" << half << endl << endl;



// Specification A3 - Variable Name Heading
    cout <<"\nVARIABLE NAMES AND VALUES\n" << "=============\n" ;
// Specification A2 - Display Variables
displayvalue("RateofStarCreation", RateofStarCreation) ;
displayvalue("PerStarWithPlanet", PerStarWithPlanet);
displayvalue("NumofPlanetstoSupportLife",  NumofPlanetstoSupportLife);
displayvalue("PerDevLife", PerDevLife);
displayvalue("PerDevInteliLife", PerDevInteliLife);
displayvalue("PerAbletoCommunicate", PerAbletoCommunicate);
displayvalue("PerAbletoCommunicate", ExpectedLifetime);


// Specification A4 - Drake Equation Heading
    cout << "\nCHANCE OF INTELLIGENT LIFE\n" << "=============\n" ;
    cout << total ;

// Program ending
ProgramEnding("\nHave a nice day professor" );

    cout << "Enter any character to end the program" ;
    cin >> ending ;

}
void displayvalue(string variable_name, float variable_output) {
cout << variable_name << " : " << variable_output << endl ;
}

void ProgramGreeting(string str, int month, int day, int year) {

    cout << "\n" << "Welcome to program; " << str << month << "/" << day << "/" << year << endl ;
}

void ProgramEnding(string  str) { 
    cout << "\nThe code is all done!!!! GOOD JOB" << str << "\n\n" ;

}