import java.util.Scanner;
// import java.util.Random;
// import java.util.Arrays;
import static java.lang.System.out; 





public class main {
    public static void main(String[] args) {  
        Scanner input = new Scanner(System.in);
        String userInput = "";
        Input_Validation VI = new Input_Validation();
        char[] letters = new char[5];
        boolean duplicate = true;
        ToString();
        for(int i = 0; i < 5; i++){
            out.print("\n\nEnter a letter a-z or A-Z: "); 
            userInput = input.next();
            // passes the string into the validateInput method to verify that it is only 1 letter
            VI.input = userInput.toString();
            // char userLetter = userInput.charAt(0);
            VI.validateInput();
            if(VI.done == true){
                for(int j = 0; j < i; j++){
                    if(VI.userLetter == letters[j]){
                        duplicate = false;
                    }
                    else duplicate = true;
                }
                if(!duplicate){
                    out.print("You entered a duplicate letter\nPlease enter a letter that you have not yet entered\n");
                    VI.done = false;
                }
                if(VI.done == true){
                    // out.print("moving " + VI.userLetter + " to the array at index: " + i + "\n");
                    letters[i] = VI.userLetter;
                    if(i == 0)out.print("You have " + (i+1) + " unique letter in the array\n");
                    else out.print("You have " + (i+1) + " unique letters in the array\n");
                }
                
            }
            
            // out.print("The bool is returinng as: " + VI. done + "\n");
            // subtracts 1 from i to allow the user to enter 5 letters even after making errors
            if(VI.done == false){i--;}
            // out.print("We are on itteration: " + i + "\n");

        }
        for(int i = 0; i < 5; i++){
            out.print(letters[i] + " ");
        }
    }
    public static void ToString(){
        out.print("\n******************************************************************************************************\n");
        out.print("You will be asked to enter letters, upper case and lower case will be considered the same\n"); 
        out.print("The program will filter out the repeated letters. Then display the distinct letters entered by the user");
        out.print("\n******************************************************************************************************\n");
    }
}