
import static java.lang.System.out;
import java.util.*;
class HotDogStandRashid{

}

class HotDogStand{
    //List if variables for each object of HotDogStand
    public String ID ;
    public String Owner ;   
    public String Address ;
    public int countSold = 0;
    public final int Price = 10;
    public final int SoldPrice = 12;
    public int Income ;
    private final String[] Locations = {"Folsom", "Sacramento", "Lodi", "Stockton", "Elk Grove"};


    public HotDogStand(){
        // put the setters in here not getters
        this.ID = setID();
        this.Owner = setOwner();
        this.Address = setAddress();
        this.Income = getIncome();
        this.countSold = setCountSold();
    }
    public int RandNumGen(int min, int max){
        Random random = new Random();
        int randNum = random.nextInt(max - min +1) + min;
        return randNum;
    }

    public String setID(){
        this.ID = String.valueOf(RandNumGen(100000000,999999999));
        return ID;
    }
    public String getID(){
        return this.ID;
    }

    public String setOwner(){
        return "Sadam";
    }
    public String getOwner(){
        return this.Owner;
    }
    public String setAddress(){
        return Locations[RandNumGen(0, 4)];
    }
    public String getAddress(){
        return this.Address; 
    }
    public int setCountSold(){
        return RandNumGen(100, 1000);
    }
    public int getCountSold(){
        return this.countSold;
    }

    public int getIncome(){
        return countSold * (SoldPrice - Price);
    }
    public String toString(){
        String s = "_________________\n";
        s += "ID#: " + this.ID + "\n";
        s += "Owner: " + this.Owner + "\n";
        s += "Address: " + this.Address + "\n";
        s += "Hot dog sold: " + this.countSold + "\n";
        s += "Income: " + this.getIncome() + "\n";
        return s;
    }
}


public class main{
    public static void main(String[] args)
    {
    
    
        
        // Declaring 3 instances of HotDogStand
        //object 1
        HotDogStand stand1 = new HotDogStand();
        //object 2
        HotDogStand stand2 = new HotDogStand();
        //object 3
        HotDogStand stand3 = new HotDogStand();

        // Counting total hotdogs sold
        int total;
        total = stand1.getCountSold() + stand2.getCountSold() + stand3.getCountSold();

        // total income
        double totalIncome = stand1.getIncome() + stand2.getIncome() + stand3.getIncome() ; 

        //call the toString method on stand 1 you created
        out.print(stand1);
        // stand1.toString();
        //call the toString method on stand 2 you created
        out.print(stand2);
        // stand2.toString();
        //call the toString method on the stand 3 you created
        out.print(stand3); 
        // stand3.toString();
        // display total hotdogs sold that you calculated
        out.println("_______________________________________________");
        out.print("Total hotdogs sold at all the stations: " + total);
        // display total income you calculated
        out.println("\n_______________________________________________");
        out.print("Total income: " + totalIncome);
        out.println("\n_______________________________________________");
    }
    
}

// class MyDriver
// {
// public static void main(String[] args)
// {
// Random rand = new Random();
// //creating three objects
// HotDogStand stand1 = new HotDogStand();
// HotDogStand stand2 = new HotDogStand();
// HotDogStand stand3 = new HotDogStand();


// //calculating the income form the stations
// double stand1Income = stand1.getIncome();
// double stand2Income = stand2.getIncome();
// double stand3Income = stand3.getIncome();
// //getting the total number of the hotdogs ordered at all the stations
// int total = stand1.getCountSold() + stand2.getCountSold()+
// stand3.getCountSold() ;
// double totalIncome = stand1.getIncome() + stand2.getIncome() + stand3.getIncome();
// //displaying the info
// System.out.println(stand1);
// System.out.println("_______________________________________________");
// System.out.println(stand2);
// System.out.println("_______________________________________________");
// System.out.println(stand3);
// System.out.println("________________________________________________");
// System.out.println("Total hotdogs sold at all the stations: " + total);
// System.out.println("________________________________________________");
// System.out.println("Total income: " + totalIncome);
// }
// }