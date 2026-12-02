import static java.lang.System.out;

public class Input_Validation
{
    static String input = "";
    static Boolean done ;
    static char userLetter = ' ';
    public static void validateInput(){
        // out.print("The string you inputed is: " + input + "\n");
        // out.print("\nthe string you passed is of size: " + input.length() + "\n");
        done = false ;
        if(input.length() > 1){
            out.print("You must enter a single letter between a-z or A-Z\n");
        }

        if(input.length() == 1 )
        {
            // takes the single string input and will capitalize it and then converts it to a char
            input = input.toUpperCase();
            userLetter = input.charAt(0);
            if(userLetter >= 'A' && userLetter <= 'Z'){
                done = true;
            }
            else{
                out.print("You must enter a letter between a-z or A-Z\n");
            }
        }
        
    }
}
