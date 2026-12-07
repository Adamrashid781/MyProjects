
// Sadam Rashid
// Final.cpp 
// Professor Fowler
// 04/24/2023

#include <iostream>
#include <string>
#include <iomanip> 
//#include <list> 
#include <algorithm>  
using namespace std ; 

// instantiation of randNo functon
int randNo(int a, int b ) ; 
// class Robot ; 
// bool compareObjects() ; 

// struct that will hold value for the position
struct position{
        int x_pos = -1 ; 
        int y_pos = -1 ; 
        // position(){
        //      cout << "\nThis struct is working good\n" ; 
        // }
    };

class Map{
public:
        // The main map
const static int size = 12 ; 
 char Board[size][size] =      {'|', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', '_', '_', ' ', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', '|', ' ', '|', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', '|', ' ', '|', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', '-', '-', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', '_', '_', ' ', '|', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', '|', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', '|', ' ', ' ', ' ', ' ', '|' ,
                                '|', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '|' } ;

    char map[size][size] =     {'|', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '|' ,
            /* y    x */        '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', '_', '_', ' ', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', '|', ' ', '|', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', '|', ' ', '|', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', '-', '-', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', '_', '_', ' ', '|', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', '|', ' ', ' ', ' ', ' ', '|' ,
                                '|', ' ', ' ', ' ', ' ', ' ', '|', ' ', ' ', ' ', ' ', '|' ,
                                '|', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '|' } ;
                               
     void display(){
        
        for(int i = 0; i < 12 ; i++){
            
            for(int j = 0; j < 12 ; j++){
                cout << map[i][j] << " "; 
            }
            cout << endl ; 
        }
    }

     void reset(){
        for(int i = 0; i < 12 ; i++){
            
            for(int j = 0; j < 12 ; j++){
                map[i][j] = Board[i][j] ; 
            }
        }     
    }
    // sets batteries into the map
     void set(int y, int x, char whatsInside){
        map[y][x] = whatsInside ; 
    }
    //  void set(position pos, char whatsInside){
    //     map[pos.y_pos][pos.x_pos] = whatsInside ; 
    // }

    char get(position& pos){
        return map[pos.y_pos][pos.x_pos] ;
    }
    char get(int y, int x){
        return map[y][x] ;
    }

    bool moveCheck(int y_pos, int x_pos){
        if(x_pos > 11 || x_pos < 1 || y_pos > 11 || y_pos < 1){
            // cout << "SHowing false\n" ; 
            return false ; 
        }
        else{
            // cout << "Show true\n" ;
             return true ; 
             }
    }
}; 


class Robot{
public: 
    int power, movecount ; 
    // these chars hold the sensor states
    char ns = ' ', es = ' ', ss = ' ', ws = ' ' ;
      
    position thisbot ;
    Map map ;
    // 1-4 are possible moves, 5 is the actual move
    // Index 0-3 = whats there ( n = 0, e = 2, s = 3, w = 4)
    // Index 4 = move
    // 0 = wall
    // 1 = open
    // 2 = battery
    // index 5 is the "fitness score" of each gene per move
    // write code to write what the 1-4 see in letters, and 5 to be a letter for the move (n,e,s,w)
    char gene[16][6] ;
        

    Robot(){    // gives 5 power to new robot, and assigns genes

        power = 5 ; 
        movecount = 0 ; 
        int x ;
        for(int i = 0; i < 16; i++){
            for(int j = 0; j < 4; j++){
                x = randNo(0, 3) ;
                if(x == 0) gene[i][j] = 'W' ; 
                if(x == 1) gene[i][j] = 'O' ; 
                if(x == 2) gene[i][j] = 'B' ;
            }
            
            for(int j = 4; j < 5; j++){
                x = randNo(1, 4) ;
                if(x == 1) gene[i][j] = 'N' ; 
                if(x == 2) gene[i][j] = 'E' ; 
                if(x == 3) gene[i][j] = 'S' ;
                if(x == 4) gene[i][j] = 'W' ; 
            }
            for(int j = 5; j < 6; j++){
                gene[i][j] = 0 ; 
                 
            } 
        }
        // randomly generates the robots spawn point 
        reset_pos() ;

    }
    // Spawns Robot
    void reset_pos(){ 
        int x, y ; 
        x = randNo(1, 11) ; 
        y = randNo(1, 11) ;
        if(map.map[y][x] == ' ' || map.map[y][x] == 'B') {
                set_pos(y, x);
        }
        else{
            while(map.map[y][x] != ' ' && map.map[y][x] != 'B'){
                x = randNo(1, 11) ; 
                y = randNo(1, 11) ; 
                if(map.map[y][x] == ' ' || map.map[y][x] == 'B') {
                    set_pos(y, x);
                    break ; 
                }
            }
        }
    }
     
    position set_pos(int new_y, int new_x){
            // cout << "current Position in set pos: " << thisbot.y_pos << " " << thisbot.x_pos << endl ;
            // supposed to check if the postion the robot is on has a 
            // bettery, if it does, it resets it to a blank and adds 5 power
            // thisbot is uninitialized until the first set_pos call, so only look at the
            // old cell once the robot has actually been placed (-1 means not placed yet)
            if(thisbot.y_pos >= 0 && map.get(thisbot) == 'B'){
               //  cout << "\nROBOT HAS EATEN BATTERY\n" ; 
                map.map[thisbot.y_pos][thisbot.x_pos] = ' ' ; 
                power += 5 ; 
            } 
            // should change the x/y_pos variables in the struct
            // with every valid move, movecount increments by 1 
            if(thisbot.y_pos >= 0){
                map.map[thisbot.y_pos][thisbot.x_pos] = ' ' ; 
            }
            thisbot.x_pos = new_x ; 
            thisbot.y_pos = new_y ; 
            map.map[thisbot.y_pos][thisbot.x_pos] = '*' ; 
            movecount++ ; 
            // cout << "New Position in set pos: " << thisbot.y_pos << " " << thisbot.x_pos << endl ; 
        return thisbot ;
    }
    void move(){
        do{
        sensors() ; 
            for(int i = 0; i < 16 ; i++){
            // count how many of the 4 sensors this one gene matches (0-4), reset for each gene
            int match = 0 ; 
            //  ( n = 0, e = 2, s = 3, w = 4)
                if(ns == gene[i][0]) match += 1 ; 
                if(es == gene[i][1]) match += 1 ; 
                if(ss == gene[i][2]) match += 1 ; 
                if(ws == gene[i][3]) match += 1 ; 
                gene[i][5] = match + '0' ; 
            }
            char tempGene[16][6] ;
            // transfers genes to the temp array to pic the best gene for the move
            for(int i = 0; i < 16; i++){
                for(int j = 0; j < 6; j++){
                    tempGene[i][j] = gene[i][j] ; 
                }
            }
    

    // sort the 2D array in descending order by moving rows based on the last int in each row
    for (int i = 0; i < 16 - 1; i++) {
        for (int j = 0; j < 16 - i - 1; j++) {
        if (tempGene[j][6 - 1] < tempGene[j + 1][6 - 1]) {
            // swap rows
            int temp[6];
            for (int k = 0; k < 6; k++) {
            temp[k] = tempGene[j][k];
            tempGene[j][k] = tempGene[j + 1][k];
            tempGene[j + 1][k] = temp[k];
            }
        }
        }
    }
            // cout << "After the switch\n" ; 
            // for(int i = 0; i < 16; i++){
            //     for(int j = 0; j < 6; j++){
            //     cout <<  tempGene[i][j] << " "; 
            //     }
            //     cout << endl ; 
            // }
        // int y = 0, x = 0 ;
        // cout << "THIS IS y; " << thisbot.y_pos << "\nTHIS IS X: " << thisbot.x_pos << endl ; 
        // y = thisbot.y_pos ; 
        // x = thisbot.x_pos ; 
        //cout << "THIS IS y; " << y << "\nTHIS IS X: " << x << endl ; 
        // cout << endl << "North: " << ns << "\neast: " << es << "\nsouth: " << ss << "\nWest: " << ws  << endl ;
       
        // if(tempGene[1][4] == 'N' ) cout << "Robot wants to move North\n" ; 
        // if(tempGene[1][4] == 'E' ) cout << "Robot wants to move East\n" ; 
        // if(tempGene[1][4] == 'S' ) cout << "Robot wants to move South\n" ; 
        // if(tempGene[1][4] == 'W' ) cout << "Robot wants to move West\n" ; 
        
        // resets the genes to have 0 for the 'fitness score' of each move
        for(int i = 0; i < 16; i++){
                for(int j = 0; j < 6; j++){
                    gene[i][5] = 0 + '0' ; 
                }
        }
        
        
        // cout << "Going through movement validation : " ; 
        if(tempGene[0][4] == 'N' ){
            // cout << "\nInside North first if\n" ; 
            if((map.get(thisbot.y_pos - 1, thisbot.x_pos) == ' ') || (map.get(thisbot.y_pos - 1, thisbot.x_pos) == 'B') || (map.get(thisbot.y_pos - 1, thisbot.x_pos) == '*') ){
               // cout << "Inside second if\n" ;
                if(map.moveCheck(thisbot.y_pos, thisbot.x_pos) == true){
                   // cout << "Inside third if\n" ;
                    thisbot.y_pos -= 1 ; 
                    set_pos(thisbot.y_pos, thisbot.x_pos) ;
                   // cout << "Moving north\n" ; 
                }
            } 
        }
        if(tempGene[0][4] == 'E'){
            // cout << "Inside East first if\n" ;
            if((map.get(thisbot.y_pos, thisbot.x_pos + 1) == ' ') || (map.get(thisbot.y_pos, thisbot.x_pos + 1)  == 'B') || (map.get(thisbot.y_pos, thisbot.x_pos + 1)  == '*')){
               // cout << "Inside second if\n" ;
                if(map.moveCheck(thisbot.y_pos, thisbot.x_pos) == true){
                   // cout << "Inside third if\n" ;
                    thisbot.x_pos += 1  ; 
                    set_pos(thisbot.y_pos, thisbot.x_pos) ;
                   // cout << "Moving east\n" ;
                }
            } 
        } 
        if(tempGene[0][4] == 'S'){
           // cout << "Inside South first if\n" ;
            if((map.get(thisbot.y_pos + 1, thisbot.x_pos) == ' ') || (map.get(thisbot.y_pos + 1 ,thisbot.x_pos) == 'B') || (map.get(thisbot.y_pos + 1, thisbot.x_pos) == '*')){
               // cout << "Inside second if\n" ;
                if(map.moveCheck(thisbot.y_pos, thisbot.x_pos) == true){
                   // cout << "Inside third if\n" ;
                    thisbot.y_pos += 1  ; 
                    set_pos(thisbot.y_pos, thisbot.x_pos) ;
                   // cout << "Moving south\n" ;
                }
            }  
        }
        if(tempGene[0][4] == 'W'){
            //cout << "Inside west first if\n" ;
            if((map.get(thisbot.y_pos, thisbot.x_pos - 1) == ' ') || (map.get(thisbot.y_pos, thisbot.x_pos - 1)  == 'B') || (map.get(thisbot.y_pos, thisbot.x_pos - 1)  == '*') ){
               // cout << "Inside second if\n" ;
                if(map.moveCheck(thisbot.y_pos, thisbot.x_pos) == true){ 
                    //cout << "Inside third if\n" ; 
                    thisbot.x_pos -= 1   ; 
                    set_pos(thisbot.y_pos, thisbot.x_pos) ;
                    // cout << "Moving west\n" ;
                }
            }  
        } 
        
            // decereases power by 1 every move
            power -= 1; 
            
            
        // map.display() ;
        }while(power > 0) ; 
    }
    void survivalBots(Robot*& ptr);
    

    // sensors function - returns unknown yet
    void sensors(){
        int sy, sx ;
        sy = thisbot.y_pos ;
        sx = thisbot.x_pos ;
        ns = map.get(sy -1, sx) ;
        es = map.get(sy, sx+ 1) ;
        ss = map.get(sy + 1, sx) ;
        ws = map.get(sy, sx - 1) ;

        // Wall detection
       if(ns == '_' || ns == '|' || ns == '-'){ ns = 'W' ; }
       if(es == '_' || es == '|' || es == '-'){ es = 'W' ; }
       if(ss == '_' || ss == '|' || ss == '-'){ ss = 'W' ; }
       if(ws == '_' || ws == '|' || ws == '-'){ ws = 'W' ; }

       // Opening detection 
       if(ns == ' ' ){ ns = 'O' ; }
       if(es == ' ' ){ es = 'O' ; }
       if(ss == ' ' ){ ss = 'O' ; }
       if(ws == ' ' ){ ws = 'O' ; }

       // Battery detection 
       if(ns == 'B' ){ ns = 'B' ; }
       if(es == 'B' ){ es = 'B' ; }
       if(ss == 'B' ){ ss = 'B' ; }
       if(ws == 'B' ){ ws = 'B' ; }
        // cout << endl << "North: " << ns << "\neast: " << es << "\nsouth: " << ss << "\nWest: " << ws << ":" << endl ; 
    }

};

void displayGenes(Robot*&); 
bool compareObjects( const Robot& a,  const Robot& b){
        return a.movecount > b.movecount ;
    }

void Robot::survivalBots(Robot*& ptr){
        int arrSize = 200, m ; 
        // sorts the array of robots
        sort(ptr, ptr + arrSize, compareObjects) ; 

        // resets all values inside the robot
        for(int i = 100; i < arrSize; i++){
            ptr[i].power = 0 ; 
            ptr[i].movecount = 0 ; 
            for(int a = 0; a < 16; a++){
                for(int b = 0; b < 6; b++){
                    ptr[i].gene[a][b] = '0' ; 
                }
            }
        }

        // resets the values of the robot + assigns the genes

        for(int i = 0; i < 100; i++){
            
            // for even number bots 0 - 100
            if(i % 2 == 0){ 
                ptr[i].power = 5 ; 
                ptr[i].movecount = 0 ;
                // copies over the first 8 genes from the first parent to child 1
                for(int a = 0; a < 8; a++){
                    for(int b = 0; b < 5; b++){
                    ptr[i+100].gene[a][b] = ptr[i].gene[a][b] ; 
                    }
                }
                // copies over the last 8 genes from the second parent to child 1
                for(int a = 8; a < 16; a++){
                    for(int b = 0; b < 5; b++){
                        ptr[i+100].gene[a][b] = ptr[i+1].gene[a][b] ; 
                    }
                }
            }
            // for odd number bots 1 - 99
            if (i % 2 != 0) {
                ptr[i].power = 5 ; 
                ptr[i].movecount = 0 ;
                // copies over the last 8 genes from the first parent to child 2
                for(int a = 8; a < 16; a++){
                    for(int b = 0; b < 5; b++){
                        ptr[i+100].gene[a][b] = ptr[i].gene[a][b] ; 
                    }
                }
                // copies over the first 8 genes from the second parent to child 2
                for(int a = 0; a < 8; a++){
                    for(int b = 0; b < 5; b++){
                        ptr[i+100].gene[a][b] = ptr[i+1].gene[a][b] ; 
                    }
                }
                m = randNo(1, 100) ; 
                if(m >= 50 && m <= 55){
                    // rows are 0-15, robots are 0-199, and there are 4 directions,
                    // so the ranges below are 0-15, 0-199 and 0-3
                    int a = randNo(0, 16) ; 
                    int i = randNo(0, 200) ;
                    int o = randNo(0, 4) ;
                    if(o == 0)ptr[i].gene[a][4] = 'N' ;
                    if(o == 1)ptr[i].gene[a][4] = 'E' ;
                    if(o == 2)ptr[i].gene[a][4] = 'S' ;
                    if(o == 3)ptr[i].gene[a][4] = 'W' ;
                     
                }
            }
            // the new robot in the bottom half was left at power 0 by the reset loop above,
            // so give it the same starting power as a new robot
            ptr[i+100].power = 5 ;
            ptr[i+100].movecount = 0 ;
        }
    

    }

int main(){
    srand(time(0)) ;
    float generationAverage = 0 ; 
    int runGen = 20000 ; 
    // Functions for robots
        // map.Reset() ;
        // map.display() ; 
        // displayGenes( robotptr) ;
Robot* robotptr = new Robot[200] ;
// turn for each generation
for(int z = 0; z < runGen; z++){
    // turn for each robot
    for(int a = 0; a < 200; a++){
        int count = 0 ; 
        // sets all the batteries on the map 
        while (count < 40) {
            int x = randNo(1, 11);
            int y = randNo(1, 11);
            
            
            if (robotptr[a].map.get(y, x) == ' ') {
                robotptr[a].map.set(y, x, 'B');
                count++;
                // cout << count << ". " << y << " " << x << " " << map.get(pos) << endl ;
            }
        }
       
        // robotptr-> move() ;
        robotptr[a].move() ; 
        // robotptr->map.display() ;

        
        
    
        // cout << "Robot " << a+1 << " moved: " << robotptr[a].movecount << " times\n";
        // cout << "NEW ROBOT MOVING NOW---------------------\n" ; 
        robotptr[a].map.reset(); 
        // cout << "This robot moved " <<robotptr[a].movecount << ".\n " ;
        
        
        count = 0 ; 

    }
    // sort(robotptr, robotptr + size, compareObjects) ;
    // cout << "AFTER THE SORT\n" ; 
    // for(int k = 0; k < 200; k++){
    //     cout << "This robot moved " <<robotptr[k].movecount << ".\n " ;
    // }
    generationAverage = 0 ; // start each generation's average from zero
    for(int i = 0; i < 200; i++){
        generationAverage += robotptr[i].movecount  ;
    }
    generationAverage = generationAverage / 200 ; 
   //  displayGenes( robotptr) ;
    cout << "Generation's " << z << " average is: " << generationAverage << endl ; 
    robotptr-> survivalBots(robotptr) ; 
    
    
    // // robotptr-> set_pos(3, 4) ;
    // robotptr->sensors() ; 
}




    delete[] robotptr ; 
    ////////////////////// END OF MAIN ////////////////////////
}
////// START OF FUNCTIONS ////////

int randNo(int a, int b ){
    int x = 0  ;
    x = (a + (rand() % b)) ;
    return x ; 
}

void displayGenes(Robot*& robotptr){
    for(int n = 0; n < 200; n++){
        cout << "Genes for robot #" <<  n << endl ; 
        for(int i = 0; i < 16 ; i++){
            
            for(int j = 0; j < 6 ; j++){
                cout << robotptr[n].gene[i][j] << " "; 
            }
            cout << endl ; 
        }
        cout << endl ; 
    }
}