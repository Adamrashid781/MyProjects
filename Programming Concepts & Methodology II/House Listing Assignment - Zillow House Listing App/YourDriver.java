 /*
Name:
Description
Date:
Self grade: self grade without an explanation will get 0/5.
testimony: I have written the code by myself and did not use unauthorized resourse. 
I am aware that If the instructor finds that the submitted code is from previos semester, I will get zero points for it.Name________
*/
import java.util.Scanner;

import javax.print.attribute.standard.MediaSize.Other;
import static java.lang.System.out;
//Do not delete the ZillowLastname 
class ZillowRashid // must change this name to include your last name
{
  // no code here
}

class House implements Comparable<Object>{
   //instance variables
   private int rooms;
   private int baths;
   private double area;
   private double price;
   private String address;
   private String zipcode;
   
   
   	//constructor
   public House(int rooms, int baths,double area,String address,double price, String zipcode){
         this.rooms = rooms;
         this.baths = baths;
         this.area = area;
         this.address = address;
         this.price = price;
         this.zipcode = zipcode;
   }
   //getter methods	
   public double getPrice() {
      return price;
   }
   public double getArea() {
      return area;
   }
   public int getRooms() {
      return rooms;
   }
   public double getBaths(){
      return baths;
   }
   public String getAddress(){
      return address;
   }
   public String getZipcode(){
      return zipcode;

   }
   //setter methods
   public void setRooms(int rooms) {
      this.rooms = rooms;
   }
   public void setBaths(int baths){
      this.baths = baths;
   }
   public void setArea(double area){
      this.area = area;
   }
   public void setPrice(double price){
      this.price = price ;
   }
	/*equals method : return true if the two houses have the same address,
      returns false otherwise*/
   public boolean equals(Object o) {
      //your code;
      if(o instanceof House){
         House otherHouse = (House)o;
         return this.address.equals(otherHouse.address);
      }
      return false;
   }
   /*
   compareTo method compares the prices of the two houses. This method can be used to list
   the houses based on the price from low to high
   */
   public int compareTo(Object o) {
   //your code
      if(o instanceof House){
         House otherHouse = (House)o;
         // if other house price is greater than this house price then return 1
         if(this.price < otherHouse.price) return 1;
         else return 0;
      }

      return -1;
   }
	/*represents a house information in a specific format. refer to the sample output*/
   public String toString() {
      String text = "Rooms: " + rooms;
      text += "\nBaths: " + baths;
      text += "\nSquare Feet: " + area ;
      text += "\nPrice: " + price ;
      text += "\nZip Code: " + zipcode ;
      text += "\nAddress: " + address ;
      text += "\n**********************\n";
      return text;
   }
	
}

class ListNode{
   private House house;
   private ListNode next;
	
   public ListNode(House house) {
      this.house = house;
   }
   public ListNode(House h, ListNode next) {
      this.house = h;
      this.next = next;
   }
   // Leave this one empty
   public ListNode(){}
	
   public House getHouse() {
      return house;
   }
   public ListNode getNext() {
      return next;
   }
   public void setNext(ListNode next) {
      this.next = next;
   }
	
}

interface List{
   public void add(int rooms, int baths, double price, double area, String address,String zipcode);  //listing a house, adds a house to the list
   public void add(int rooms, int baths,  double area, String address,double price, String zipcode, int index);//adding  a house to the list at the given index
   public void remove(String address);//removing a house from the list with the given address
   public int size();//returns the number of the houses in the list
   public String toString();//returns  list all the houses
   public String search(int room); //returns the list all the houses with the given number of the rooms 
   public String search(int room, int bath); //returns the  list all the houses with the given number of the rooms and baths 
   public String search(String zipcode);// returns all the houses with the given zipcode
}

class Zillow implements List{
   private ListNode head;
   public static int size = 0;
	
   public Zillow() {
      head = null;
   }
  // constructor
   public Zillow(House house) {
      head = new ListNode(house);
      size++;
   }
   /*adds a house to the end of the listlist */
   public void add(int rooms, int baths, double price, double area, String address,String zipcode)
   {
      House house = new House(rooms, baths, area, address, price, zipcode);
      if(head == null){
         head = new ListNode(house);
      }
      else{
         ListNode cur = head ;
         while(cur.getNext() != null){
            cur = cur.getNext() ; 
         }
         cur.setNext(new ListNode(house)); 
         // head = cur ;
      }
   }
   
   /*add a house to the list at the given index*/
   public void add(int rooms, int baths,  double area, String address,double price, String zipcode, int index)
   {
      House house = new House(rooms, baths, area, address, price, zipcode);
      if(head == null){
         head = new ListNode(house);
      }
      else{
         int count = 0;
         ListNode temp ;
         ListNode cur = head ;
         // count is used to reach the correct element in the list to insert the house we want into this position
         while(count < index){
            count++;
            cur = cur.getNext();
         }
         // Holds the value of the current node at index
         temp = cur.getNext();
         // Assigns what was cur.getNext() with house we want to add and points that node to 
         // temp to relink the list
         cur.setNext(new ListNode(house, temp));
      }
   }

	/*removes a house from the list with the given address*/
   public void remove(String address)
   {
      //your code
      if(head == null){
         return;
      }
      // checks if the head node is the one we wanna remove
      // if it is, we set its address to the next node address
      // thus "removing" the node
      // and decrement size
      if(head.getHouse().getAddress().equals(address)){
         head = head.getNext();
         size--;
         return;
      }

      // if the head node is not the one we want to remove then we iterate through
      // the list searching for the one we want to remove
      // when we find it, we set its address to the next node address 
      // this "removes" the node with the selected address
      // and we decrement the size by 1
      ListNode cur = head;
      while(cur.getNext() != null){
         if(cur.getNext().getHouse().getAddress().equals(address)){
            cur.setNext(cur.getNext().getNext());
            size--;
            return;
         }
         cur = cur.getNext();
      }
   }

  /*returns the size of the list*/
  	
   public int size(){
      return  size;
   }
	/*returns a string with the list of all the houses*/
   public String toString() {
      String list = "";
      ListNode cur = head;
      while(cur != null){
         list += cur.getHouse().toString();
         cur = cur.getNext();
      }
      return list;
   }

   
  /*this method searches the list to find all the houses with the given number of the rooms
  create a string of all the houses and returns the string*/
 
   public String search(int rooms) {
      String list = "";
      if(head == null )  { 
         return null; 
      }else {
         ListNode curr = head; 
         while(curr!= null)
         {
            if(curr.getHouse().getRooms() == rooms)
            {
               list = list + curr.getHouse().toString();
            }
            curr = curr.getNext();
               
         }
         return list;
      }
   }
   
   //searches the list to find all all the houses with the specific number of roooms and bath
   public String search(int rooms, int baths) 
   {
      String list = "";
      if(head == null) return null;
      else{
         ListNode cur = head;
         while(cur != null){
            if(cur.getHouse().getRooms() == rooms && cur.getHouse().getBaths() == baths){
               list += cur.getHouse().toString();
            }
            cur = cur.getNext();
         }
         return list;
      }
   }
   /*Searches the list to find all the houses at the given zipcode*/
   public String search(String zipcode)
   {
      String list = "";
      if(head == null )  { 
         return null; 
      }else {
         ListNode curr = head; 
         while(curr!= null)
         {
            if(curr.getHouse().getZipcode().equals(zipcode))
            {
               list = list + curr.getHouse().toString();  //creating the string
            }
            curr = curr.getNext();
               
         }
         return list;
      }
   
   }
   /*Searches the list to find the most expensive house in the market*/
   public House mostExpensiveHouse()
   {
      if(head == null) return null;
      else{
         ListNode cur = head;
         House mostExpensive = null ;
         double price = Integer.MIN_VALUE ;
         while(cur.getNext() != null){
            if(cur.getHouse().getPrice() > price){
               mostExpensive = cur.getHouse();
               out.print("we are in the while loop and if statement");
               price = cur.getHouse().getPrice();
            }
            cur = cur.getNext();
         }
         return mostExpensive ;  
      }
   }
   /*Searches the list to find the least expensive house in the list*/
   public House leastExpensiveHouse()
   { 
      if(head == null) {
         return null;
      }
      else{
         //make a copy of the head node
         ListNode cur = head;
         
         //declare a variable of type House set it to null
         House leastExpensive = null;
         
         //declare a variable for the price set it to  a max value
         double price = Integer.MAX_VALUE;
         
      	while(cur.getNext() != null)
         { 
            if(cur.getHouse().getPrice() < price){
               leastExpensive = cur.getHouse();
               price = cur.getHouse().getPrice();
            } 
            cur = cur.getNext();
         }//end while
      
      return leastExpensive;
      }  

      
   }
}  
/*implement your own driver similar to the given one. You must use if/else and not switches.
Codes with switches will get zero points out of 15
the house objects must be created by you and not copying mine
*/
public class YourDriver
{
   public static void main(String[] args){
      Zillow  list = new Zillow();
   // public House(int rooms, int baths,double area,String address,double price, String zipcode){
   //add(int rooms, int baths, double price, double area, String address,String zipcode) {
      list.add(2,3,710000,1200,"Maple Avenue", "95242");
      list.add(4,3,1700000,3000,"Oak Street", "95242");
      list.add(2,2,650000,1400,"Milbrook Drive", "95242");
      list.add(2,3,600000,1200,"Pine Road", "95240");
      list.add(2,3,750000,12500,"Cedar Lane", "95240");
      list.add(2,3,700000,1100,"Birch Court", "95762");
      list.add(5,4,1650000,2300,"Elm Drive", "95762");
      list.add(3,2,722000,2300,"Willow Way", "95240");

      //list.add(2,3,710000,1200,"Sahnnan Bay Drive", "95677");
      Scanner kb = new Scanner(System.in);

      boolean done = true;
      while(done){
         choice(); 
         out.println("Select an option: ");
         int choice = kb.nextInt();

         switch(choice){
            case 1: System.out.print("Enter the zipcode: ");
               String zip = kb.next();
               String s = list.search(zip);
               if (s.length() != 0)
                  System.out.println(s);
               else
                  System.out.println("No house was found with that Zip Code.");   
               break;

            case 2: System.out.print("Enter the number of the rooms: ");
               int rooms = kb.nextInt();
               s = list.search(rooms);
               if (s.length() != 0)
                  System.out.println(s);
               else
                  System.out.println("No house was found with that number of rooms.");
               break;

            case 3: System.out.print("Enter the number of the rooms: ");
               rooms = kb.nextInt();
               out.print("Enter the number of the baths: ");
               int baths = kb.nextInt();
               s = list.search(rooms, baths);
               if (s.length() != 0) 
                  System.out.println(s);
               else
                  System.out.println("No house was found with that number of rooms and baths.");
               break;

            case 4:System.out.print("Enter the address of the house: ");
               kb.nextLine();
               String address  = kb.nextLine();
               list.remove(address);
                  if (address.length() != 0)
                     System.out.println(address);
                  else
                     System.out.println("No house was found with that address.");
               break;

            case 5:System.out.print("Enter the number of the rooms: ");
               rooms = kb.nextInt();
               System.out.print("Enter the number of the baths: ");
               baths = kb.nextInt();
               System.out.print("Enter the price of the house: ");
               double price = kb.nextDouble();
               System.out.print("Enter the sqaure feet of the house: ");
               double area = kb.nextDouble();
               System.out.print("Enter the zip code: ");
               zip = kb.next();
               kb.nextLine();
               System.out.print("Enter the address: ");
               address = kb.nextLine();
                    //int rooms, int baths, double price, double area, String address,String zipcode)
               list.add(rooms, baths,price,area,address,zip);
               break;

            case 6: System.out.println(list);
               break;
            
            case 7:System.out.println(list.mostExpensiveHouse()); 
               break;
            
            case 8: System.out.println(list.leastExpensiveHouse()); 
               break;   
            
            case 9: System.exit(0);
               break;

         }

      }




   }
   public static void choice()
   {
      System.out.println("\n*********************************************************\n");
      System.out.println("Enter 1 to list the houses based on the zipcode");
      System.out.println("Enter 2 to list the houses based on the number of the rooms");
      System.out.println("Enter 3 to list the houses with the number of rooms and baths");
      System.out.println("Enter 4 to remove a house from the list");
      System.out.println("Enter 5 to add a house to the list");
      System.out.println("Enter 6 to list all the houses");
      System.out.println("Enter 7 to list the most expensive house");
      System.out.println("Enter 8 to list the least expensive house");
      System.out.println("Enter 9 to exit the program");
      System.out.println("***************************************************\n");
   }
   

}


/*Do not delete the Driver class
Your program will be graded based on the running of the given Driver. Make sure that the output of your code matches 
exactly the given output. Otherwise a lot of points will be lost*/
// public class Driver
// {
//    public static void main(String[] args)
//    {
//       Zillow  list = new Zillow();
//    // public House(int rooms, int baths,double area,String address,double price, String zipcode){
//    //add(int rooms, int baths, double price, double area, String address,String zipcode) {
//       list.add(2,3,710000,1200,"Sahnnan Bay Drive", "95677");
//       list.add(4,3,1700000,3000,"Miners Cir", "95677");
//       list.add(2,2,650000,1400,"Albatroos Way", "95677");
//       list.add(2,3,600000,1200,"Halidon Drive", "95630");
//       list.add(2,3,750000,12500,"Taylor St", "95630");
//       list.add(2,3,700000,1100,"Canyon Drive", "95762");
//       list.add(5,4,1650000,2300,"Ridge View Drive", "95762");
//       list.add(3,2,722000,2300,"Vila Flor", "95630");
      
//      // System.out.println(list);
//       Scanner kb = new Scanner(System.in);
//       while(true)
//       {
//          choice();
//          System.out.print("Select an option: ");
//          int option = kb.nextInt();
//          switch(option)
//          {
//             case 1: System.out.print("Enter the zipcode: ");
//                String zip = kb.next();
//                String s = list.search(zip);
//                if (s.length() != 0)
//                   System.out.println(s);
//                else
//                   System.out.println("No house was found");   
//                break;
//             case 2: System.out.print("Enter the number of the rooms: ");
//                int rooms = kb.nextInt();
//                s = list.search(rooms);
//                if (s.length() != 0)
//                   System.out.println(s);
//                else
//                   System.out.println("No house was found");
//                break;
//             case 3: System.out.print("Enter the number of the rooms: ");
//                rooms = kb.nextInt();
//                out.print("Enter the number of the baths: ");
//                int baths = kb.nextInt();
//                s = list.search(rooms, baths);
//                if (s.length() != 0) 
//                   System.out.println(s);
//                else
//                   System.out.println("No house was found");
//                break;
//             case 4:System.out.print("Enter the address of the house: ");
//                kb.nextLine();
//                String address  = kb.nextLine();
//                list.remove(address);
//                    //if (s.length() != 0)
//                      // System.out.println(s);
//                   // else
//                       //System.out.println("No house wasfound");
//                break;
//             case 5:System.out.print("Enter the number of the rooms: ");
//                rooms = kb.nextInt();
//                System.out.print("Enter the number of the baths: ");
//                baths = kb.nextInt();
//                System.out.print("Enter the price of the house: ");
//                double price = kb.nextDouble();
//                System.out.print("Enter the sqaure feet of the house: ");
//                double area = kb.nextDouble();
//                System.out.print("Enter the zip code: ");
//                zip = kb.next();
//                kb.nextLine();
//                System.out.print("Enter the address: ");
//                address = kb.nextLine();
//                     //int rooms, int baths, double price, double area, String address,String zipcode)
//                list.add(rooms, baths,price,area,address,zip);
//                break;

//             case 6: System.out.println(list);
//                break;
            
            
//             case 7:System.out.println(list.mostExpensiveHouse()); 
//                break;
            
//             case 8: System.out.println(list.leastExpensiveHouse()); 
//                break;   
            
         
            
//          } 
//       }
//    }   
// }


