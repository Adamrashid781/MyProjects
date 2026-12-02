import java.util.*;
import static java.lang.System.out;
class InstagramRashid{
   //no code here
}
class User implements Comparable<Object> {
   private String first;
   private String last;
   private String username;
   private boolean followBack; 
   //add an attribute of your choice
   private boolean ofAge;
   
   //make sure to include the attribute of your choice in the constructor     
   public User(boolean followBack, boolean ofAge, String first, String last, String username){
       //your code
       // need to add my own variable or something in here
      this.followBack = followBack;
      this.first = first;
      this.last = last;
      this.username = username;
      this.ofAge = ofAge;
   }
   public boolean getFollow(){
      return followBack; // must change this line
   }
   public void unfollow(){
      followBack = false;
   }
   public void follow(){
      followBack = true;
   }
   public String getFirst() {
      return first;
   }
   public String getLast() {
      return last;
   }

   public void setFirst(String first) {
      this.first = first;
   }
   public void setLast(String last) {
      this.last = last;
   }
   public String getUsername(){
      return username; 
   }
   public int compareTo(Object o) {
      //your code
      if( o instanceof User){
         User otherUser = (User)o;
         return this.username.compareToIgnoreCase(otherUser.username);
      }
      else throw new ClassCastException("Can't compare user with non-User object\n");
   }
   public boolean equals(User other) {
      return this.username.equalsIgnoreCase(other.username);
   }
   public String toString() {
     //your code
      String text = "User Name: " + username ;
      text += "\nFirst Name: " + first ;
      text += "\nLast Name: " + last;
      if(followBack){
         text += "\nYou are following this person.\n";
      }
      else{
         text += "\nYou are not following this person.\n";}
      return text; 
   }
   //getter method for the attribute you added
   public String getAge(){
      if(ofAge) return "User is of age";
      else return "User is not of age";
   }
   
   //setter method for the attribute you added
   public void setAge(boolean ofAge){
      this.ofAge = ofAge;
   }

}
class Instagram{
   private ArrayList<User> app;

   public Instagram(){
      app = new ArrayList<User>();
   }
   public void followBack(String first, String last){
       //your code
      String s1 = first + " " + last;
      String s2 = "";
      for(int i = 0; i < app.size(); i++){
         s2 = app.get(i).getFirst() + " " + app.get(i).getLast();
         if(s1.equalsIgnoreCase(s2)){
            if(app.get(i).getFollow()){
               out.print("You already follow this person!\n");
               break;
            }
            app.get(i).follow();
         }
      }
   }
   public boolean follow(boolean followBack, boolean ofAge, String first, String last, String username) {
          	//your code
      User u = new User(followBack, ofAge, first, last, username);
      if(!find(first, last)){
         app.add(u);
         out.print("You are now following " + first + " " + last + "\n");
         return true;
      }
      else{
         out.print("You are already following " + first + " " + last + "\n");
         return false;
      }
   }
     
    /*This method removes the person from the list meaning that they are not following you
    and you are not following them*/
   public boolean delete(String first, String last ) {
       //your code
      String s1 = first + " " + last;
      String s2 = "";
      if(find(first, last)){
         for(int i = 0; i < app.size(); i++){
            s2 = app.get(i).getFirst() + " " + app.get(i).getLast();
            if(s1.equalsIgnoreCase(s2)){
               app.remove(i);
               out.print("You are no longer following " + first + " " + last + "\n");
               return true;
            }
         }
      }
      return false; 
   }

   public boolean find(String first, String last) {
      for(int i = 0; i < app.size(); i++){
         if(!app.get(i).getFirst().equalsIgnoreCase(first) && !app.get(i).getLast().equalsIgnoreCase(last)){
            return true;
         }
      } 
      
      return false; 
   }

   public ArrayList<User >getList(){
      return app;
   }
   public int followersNum(){
      int size = app.size();
      return size;
   }
   public int followingsNum()
   {
      int followSize = 0;
      for(int i = 0; i < app.size(); i++){
         if(app.get(i).getFollow()){
            followSize++;
         }
      }
      return followSize;// must change      
   } 
   public String toString() { 
     //your code
   String s = "";
   for(int i = 0; i < app.size(); i++){
      s += (i+1) + ": " + app.get(i).getFirst() + " " + app.get(i).getLast() + "\n";
   }
      return s; 
   
   }
}
/* create your own driver here
Must create a list with 5 users.
Make sure to call all the methods you wrote */
public class MyDriver
{
   public static void main(String[] args)
   {
      Instagram myAccount = new Instagram();
      
    	/*Adding followers to your list*/
      /*the boolean field indicates whether you want to follow them back*/
      myAccount.follow(true, true, "Sadam", "Rashid", "Sadam_1948"); // must modify this line to include the added attribute
      myAccount.follow(false, true, "Dania", "Rashid",  "DRashid"); //// must modify this line to include the added attribute
      myAccount.follow(true, true, "Yusra", "Rashid",  "Yusra_Rashid"); //// must modify this line to include the added attribute
      myAccount.follow(true, true, "Zayn", "Rashid", "ZAYNO_Rashid");//// must modify this line to include the added attribute
      myAccount.follow(false, true, "Tutu", "Rashid", "TuTuRa");//// must modify this line to include the added attribute
      
    	/*Displaying your followers*/
      System.out.println("These are the people you are following\n");
      System.out.println(myAccount);
    	
      /*Unfollowing a user*/
      System.out.println("Removing Zayn Rashid from your followers list");
      myAccount.delete("Zayn", "Rashid");
   	
      /*Displaying the list*/
      System.out.println("List of followers after removing Zayn Rashid");
      System.out.println(myAccount);
   	
      /*adding a new follower*/
      System.out.println("Adding Elon Musk to your list of followers");
      myAccount.follow(true,true, "Elon", "Musk", "ElonM");
      
      /*Dipslying the followers*/
      System.out.println("List of followers after adding Elon Musk:");
      System.out.println(myAccount);
   	
      /*Searching for a follower*/
      System.out.println("Searching for Dania Rashid in your followers list");
      if(myAccount.find("Dania", "Rashid") == false) {
         System.out.println("Dania Rashid is not in your list of followers");
         System.out.println("\n***************************");   
         System.out.println("You are following " + myAccount.followersNum() + " people");
      
         System.out.println("You have " + myAccount.followingsNum() + " followers");  
         System.out.println(myAccount);
         Scanner kb = new Scanner(System.in);
         System.out.println("Enter the first name and the last name of the person that you want to follow back: ");
      
         String first =kb.next();
         String last = kb.next();
         myAccount.followBack(first, last);
      
         System.out.println(myAccount);
      
      
      //your code here: should be similar to the given driver below
   }
   }
}

/*below is a sample driver. Do not remove this driver from your code when submitting it*/
class Driver{
   public static void main(String[]args) {
      Instagram myInsta = new Instagram();
      
    	/*Adding followers to your list*/
      /*the boolean field indicates whether you want to follow them back*/
      myInsta.follow(true, true, "Matthew", "Philips", "MatPhil"); // must modify this line to include the added attribute
      myInsta.follow(false, true, "Gary", "Kane",  "GKane"); //// must modify this line to include the added attribute
      myInsta.follow(true, true, "Robert", "Kenny",  "RKenny"); //// must modify this line to include the added attribute
      myInsta.follow(true, true, "Bill", "Fitch", "BillF");//// must modify this line to include the added attribute
      myInsta.follow(false, true, "Trevor", "Schlulz", "TrevorS");//// must modify this line to include the added attribute
      
    	/*Displaying your followers*/
      System.out.println("Your followers informations\n");
      System.out.println(myInsta);
    	
      /*Unfollowing a user*/
      System.out.println("Removing Robert Kenny from your followers list");
      myInsta.delete("Robert", "Kenny");
   	
      /*Displaying the list*/
      System.out.println("List of followers after removing Robert Kenny");
      System.out.println(myInsta);
   	
      /*adding a new follower*/
      System.out.println("Adding Elon Musk to your list of followers");
      myInsta.follow(true,true, "Elon", "Musk", "ElonM");
      
      /*Dipslying the followers*/
      System.out.println("List of your followers:");
      System.out.println(myInsta);
   	
      /*Searching for a follower*/
      System.out.println("Searching for Stonewall Jackson(StonW) in your followers list");
      if(myInsta.find("Jackson", "Stonewall") == false) {
         System.out.println("Stonewall Jackson is not in your list of followers");
         System.out.println("\n***************************");   
         System.out.println("You are following " + myInsta.followersNum() + " people");
      
         System.out.println("You have " + myInsta.followingsNum() + " followers");  
         System.out.println(myInsta);
         Scanner kb = new Scanner(System.in);
         System.out.println("Enter the first name and the last name of the person that you want to follow back: ");
      
         String first =kb.next();
         String last = kb.next();
          
         myInsta.followBack(first, last);
      
         System.out.println(myInsta);
      
      }
   	
   }
}