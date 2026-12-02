
import static java.lang.System.out;
import java.util.*;


/* 
 * @author Sadam Rashid
 * 
 * In package class, initilaize the variables and calculate the cost of standard shipping costs while printing the address and costs
 */
class Package{
    public Package(String name, String address, String city, String state, String ZIP,
                    double weight_in_ounces, double cost_per_ounce) {
        Name = name;
        Address = address;
        City = city;
        State = state; 
        Zip = ZIP;        
        this.weight_in_ounces = weight_in_ounces;
        this.cost_per_ounce = cost_per_ounce;
    }
    public String Name;
    public String Address;
    public String City;
    public String State;
    public String Zip;
    public double weight_in_ounces;
    public double cost_per_ounce;

    /*
     * Calculate the standard cost of the package
     */
    public double calculateCost(){
        return weight_in_ounces * cost_per_ounce;
    }
    /*
     * Print the address and cost
     */
    public String toString(){
        return("Name: " + Name + "\n" + "Address: " + Address + "\n" + "City: "
        + City + "\n" + "State: " + State + "\n" + "ZIP: " + Zip + "\n" + "Weight(oz): " + weight_in_ounces
        + "\n" + "Cost of shipping per ounce: " + cost_per_ounce +
        "\nTotal Basic Shipping Cost: " + String.format("%.2f",calculateCost()) + "\n\n");
    
    }
}

class TwoDayPackage extends Package{
    public TwoDayPackage(String name, String address, String city, String state, String ZIP,
    double weight_in_ounces, double cost_per_ounce){
        super(name , address, city, state, ZIP, weight_in_ounces, cost_per_ounce) ;
    }

    static double flatFee = 3.50;
    /*
     * Calculate the standard cost of the package + flat fee and return the total cost
     */
    public double calculateCost(){
        double total = super.calculateCost() + flatFee;
        return total;
    }
    /*
     * Calculate the standard cost of the package
     */
    public double standardDelivery(){
        return super.calculateCost() ;
    }
    /*
     * Print the address and cost
     */
    public String toString(){
        return("Name: " + Name + "\n" + "Address: " + Address + "\n" + "City: "
        + City + "\n" + "State: " + State + "\n" + "ZIP: " + Zip + "\n" + "Weight(oz): " + weight_in_ounces
        + "\n" + "Cost of shipping per ounce: " + cost_per_ounce + "\n" + "Total basic shipping cost: " + String.format("%.2f",standardDelivery()) 
        + "\nAdd Flat Two Day Fee: " + flatFee + "\nTotal TwoDay Shipping Fee Cost: " + String.format("%.2f",calculateCost()) + "\n\n");
    }
}

class OvernightPackage extends Package{
    public OvernightPackage(String name, String address, String city, String state, String ZIP,
    double weight_in_ounces, double cost_per_ounce){
        super(name , address, city, state, ZIP, weight_in_ounces, cost_per_ounce);
    }
    static double overNightFee = .45;
    /*
     * Calculate the cost of the package with the overnight fee * weight in ounces and return the total cost
     */
    public double calculateCost(){
        double total = super.calculateCost() + overNightFee * weight_in_ounces;
        return total;
    }
    /*
     * Calculate the standard cost of the package
     */
    public double standardDelivery(){
        return super.calculateCost() ;
    }

    /*
     * Print the address and cost
     */
    public String toString(){
        return("Name: " + Name + "\n" + "Address: " + Address + "\n" + "City: "
        + City + "\n" + "State: " + State + "\n" + "ZIP: " + Zip + "\n" + "Weight(oz): " + weight_in_ounces
        + "\n" + "Cost of shipping per ounce: " + cost_per_ounce + "\n" + "Total basic shipping cost: " + String.format("%.2f",standardDelivery()) 
        + "\nAdd Overnight Fee: " + overNightFee + "\nTotal Overnight Shipping Fee Cost: " + String.format("%.2f",calculateCost()) +  "\n\n" );
    }

}
public class main {
    public static void main(String[] args) {
        /*
         * Create 3 packages and assign to them all of the variables and weight and cost per box
         */
        Package package1 = new Package("John Doe 1", "123 Main Street", "Anytown", "CA", "12345", 3.75, .67);
        TwoDayPackage package2 = new TwoDayPackage("John Doe 2", "123 Main Street", "Anytown", "CA", "12345", 3.75, .67);
        OvernightPackage package3 = new OvernightPackage("John Doe 3", "123 Main Street", "Anytown", "CA", "12345", 3.75, .67);
        // out.print(package1.calculateCost());
        // out.print(package2.calculateCost());
        // out.print(package3.calculateCost());
        Package[] packageArray = {package1, package2, package3}; // packageArray

        /*
         * Print the address and cost of each package
         */
        out.print(package1.toString());
        out.print(package2.toString());
        out.print(package3.toString());

        out.print("\nTotal cost of packages: " + String.format("%.2f", totalCostCalculator(packageArray)));


    }
    /* 
     * Calculate the total cost of the packages
     */
    public static double totalCostCalculator(Package[] packageArray){
        double total = 0;
        for(int i = 0; i < packageArray.length; i++){
            total += packageArray[i].calculateCost();
        }
        return total;
    }
    
}
