// package AirPlane_Assignemnt;
import java.util.*;
import static java.lang.System.out; 
import java.util.Random;
class AirplaneRashid
{
  //no code goes here
}
class Person{
   //implement your code here
   String fName;
   String lName;
   String phone;
   
   Person(String fName, String lName, String phone){
      this.fName = fName;
      this.lName = lName;
      this.phone = phone;
   }
   public void setName(String fName, String lName){
      this.fName = fName;
      this.lName = lName;
   }
   public String getFirst(){
      return fName ;
   }
   public String getLast(){
      return lName;
   }
   public void setPhone(String phone){
      this.phone = phone;
   }
   public String getPhone(){
      return phone;
   }
   public String toString(){
      return fName + " " + lName + " " + phone;
   }
   public boolean equals(Object o){
      if (o instanceof Person) {
            Person p = (Person)o;
            return fName.equals(p.fName) && lName.equals(p.lName);
      } 
         else return false;
   }

}
class RandNum{
   public static int RandNumGen(int min, int max){
      Random random = new Random();
      int randNum = random.nextInt(max - min +1) + min;
      return randNum;
   }
}

class Passenger extends Person{
	//implement your code here
   int seatNumber;
   String classType;
   String ticketId;
   
   public Passenger(String fName, String lName, String ticketId, int seatNumber, String classType, String phone){
      super(fName, lName, phone) ;
      this.seatNumber = seatNumber;
      this.classType = classType;
      this.ticketId = ticketId;
   }
   public void changeSeatNumber(int num){
      seatNumber = num;
   }
   public void setClass(String newClass){
      classType = newClass;
   }
   public String getClassType(){
      return classType;
   }
   public int getSeat(){
      return seatNumber;
   }
   public void setTicketId(String ticket){
      ticketId = ticket;
   }
   public String getTicketId(){
      return ticketId;
   }

   public String toString(){
      return fName + " " + lName + " " + phone + " " + seatNumber + " " + classType + " " + ticketId;
   }
   
}

interface list {   
   public boolean add(Object o);
   public Object search(Object o);
   public boolean delete(Object o);
   public void printLast();
   public void takeOff();
}


class Airplane implements list{
    //declare the instance variable
   public int counter = 0;
   public boolean takenOff ;
   public int planeNum;
   private Passenger[] plane ;
   //implement the constructor
   public Airplane(int planeNum){
      this.planeNum = planeNum; 
      plane = new Passenger[0];
      counter = plane.length; 
      takenOff = false ;
      planeNum = RandNum.RandNumGen(11111, 99999);
   }
   public boolean add(Object o) {
      if(takenOff){
         out.print("Plane has already taken off. No passengers can be deleted\n");
         return false;
      }
      if(!(o instanceof Passenger)){
         out.print("Object is not a passenger\n");
         return false;
      }
      counter++;
      Passenger[] temp = new Passenger[counter] ;
      for(int i = 0; i < plane.length; i++){
         temp[i] = plane[i];
      }
      temp[counter-1] = (Passenger)o;
      plane = temp;
      out.print("Passenger has been added\n");
      return true ;
   }

   public Object search(Object o) {
   	//complete this method
      boolean b = o instanceof String; 
      if(!b){
         return null; 
      }
      String name = (String)o; 
      for(int i = 0; i < plane.length; i++) {  
         if(plane[i]!= null && plane[i].getLast().equalsIgnoreCase(name))  { 
            return plane[i];   //returning the found object } 
         }
      }
      return null;
   }

   public boolean delete(Object o) {
   	//complete this method
      // must decrement counter every time a passenger is deleted
      if(takenOff){
         out.print("Plane has already taken off. No passengers can be deleted\n");
         return false;
      }
      boolean b = o instanceof Passenger; 
      if(!b){
         return false; 
      }
      Passenger p = (Passenger)o;
      Passenger[] temp = new Passenger[counter - 1];
      for(int i = 0; i < plane.length; i++){
         if(p != plane[i]){
            temp[i] = plane[i];
         }
      }
      plane = temp;
      counter--;
      out.print("Passenger has been deleted, counter has been decremented\n");
      return true;
   }

   public void printLast() {
   	//complete this method
      out.print("The last names of the passengers are: \n");
      for(int i = 0; i < plane.length; i++){
         if(plane[i] == null){
            break;
         }
         out.print(plane[i].getLast() + "\n");
      }
   }

   public void takeOff() {
   	//complete this method
      takenOff = true;
   }
   public int getCount(){
      return counter;
   }
   public String toString(){
      String result = "";
      for(Passenger p : plane){
         if(p == null){
            break;
         }
         // out.print(p + "\n");
         result += p.toString() ;
         result += "\n";
      }
      // String text = "Name: " + p.fName ;
      // text += "\nLast Name: " + p.lName;
      // text += "\nPhone: " + p.phone;
      // text += "\nSeat Number: " + p.seatNumber;
      // text += "\nTicket Id: " + p.ticketId;
      return result;
   }
}
/* Do not delete the given driver , The class Driver must be in your code when you submit it
Once you complete all the classes uncommnet the given driver to test your code.*/
	
/*class Driver {
   public static void main(String[]args) {
      Scanner in = new Scanner(System.in);
   	
      Scanner kb = new Scanner(System.in);
      Airplane plane = new Airplane(817345);
      Passenger p1 = new Passenger("Bobbys", "Smith", "123456789", 1, "First class", "916-222-3333");
      Passenger p2 = new Passenger("Johnny", "Apples", "987654321", 8, "Business class", "818-000-1234");
      Passenger p3 = new Passenger("Tommy", "Jerrys", "567123489", 32, "Economy class","202-222-3333");
      Passenger p4 = new Passenger("Candy", "Cruze", "982134567", 15, "Premium Economy class","707-444-5555");
      
      //this passenger will be added after take off
      Passenger p5 = new Passenger("Kalotiii", "Aaronn", "762134589", 5, "Economy plus","817-222-6666");
      
      plane.add(p1);
      plane.add(p2);
      plane.add(p3);
      plane.add(p4);
      System.out.println("The palne is about to take off");
      plane.takeOff();
      System.out.println("adding a passenger after take off");
      plane.add(p5);
      String repeat = "";
      while(plane.getCount() > 0) 
      {
      
         System.out.println("Here is the list of the passengers in this plane");
         System.out.println("There are " + plane.getCount() + " Passengers on this plane"); 
         System.out.println(plane + "\n");
      
         System.out.println("Testing the printLast method to display the last names");
         plane.printLast();  
         System.out.println();
         
         System.out.println("Testing the static method getCount");
         System.out.println("This train has " + plane.getCount() + " Passengers\n");
         
         System.out.print("Enter the last name of the passenger to search for: ");
         String lastName = in.nextLine();
         System.out.println(plane.search(lastName));
         System.out.println();
         
         System.out.println("Testing the delete method");
         System.out.print("Enter the last name of the passenger to be deleted: ");
         String last = in.nextLine();
         plane.delete(last);
         System.out.println("Passenger " + last + " has been removed from the list\n");
         
         System.out.println("Here is the updated list");
         System.out.println(plane);
         System.out.println("*********************");
         System.out.print("Press any key to continue : ");
         repeat = kb.nextLine();
      }
      System.out.println("No passenger left on this airplane");
   	
   }
}*/
/*Complete the following driver to include the required code.*/
/*20 points is allocated for this driver*/
public class yourDriver{
   public static void main(String[]args){
      //implement your code here
         // Scanner in = new Scanner(System.in);
         
         Scanner kb = new Scanner(System.in);
         Airplane plane = new Airplane(817345);
         Passenger p1 = new Passenger("Dania", "Rashid", "123456789", 5, "First class", "916-222-3333");
         Passenger p2 = new Passenger("Susu", "Manasra", "987654321", 2, "First class", "818-000-1234");
         Passenger p3 = new Passenger("Ola", "Rasheed", "567123489", 3, "First class","202-222-3333");
         Passenger p4 = new Passenger("Yusra", "Rashid", "982134567", 1, "First Economy class","707-444-5555");
         
         //this passenger will be added after take off
         Passenger p5 = new Passenger("Kalotiii", "Aaronn", "762134589", 5, "Economy plus","817-222-6666");


         plane.add(p1);
         plane.add(p2);
         plane.add(p3);
         plane.add(p4);
         System.out.println("The plane is about to take off");
         plane.takeOff();
         System.out.println("attempting to add a passenger after take off");
         plane.add(p5);
         String repeat = "";
         
         
         System.out.println("Here is the list of the passengers in this plane");
         System.out.println("There are " + plane.getCount() + " Passengers on this plane"); 
         System.out.println(plane + "\n");
      
         System.out.println("Testing the printLast method to display the last names");
         plane.printLast();  
         System.out.println();
         
         System.out.println("Testing the static method getCount");
         System.out.println("This train has " + plane.getCount() + " Passengers\n");
         
         System.out.print("Enter the last name of the passenger to search for: ");
         String lastName = kb.nextLine();
         System.out.println(plane.search(lastName));
         System.out.println();
         
         System.out.println("Testing the delete method");
         System.out.print("Enter the last name of the passenger to be deleted: ");
         String last = kb.nextLine();
         plane.delete(last);
         // System.out.println("Passenger " + last + " has been removed from the list\n");
         
         System.out.println("Here is the updated list");
         System.out.println(plane.toString());
         System.out.println("*********************");
         System.out.print("Press any key to continue : ");
         repeat = kb.nextLine();
         
         


   }
   
}

