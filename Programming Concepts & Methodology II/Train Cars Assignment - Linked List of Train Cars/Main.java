import java.util.*;
import java.io.*;

class Amtrack{
public Car front;
public Car getFront(){
    return this.front;
  }

  public Amtrack(){
    front = null;
  }
    

  public  void  attachCar(String stopName,int carPosition,String schoolName) {
    // write code to create a new car with the details that are given as input
    Car newCar = new Car(stopName,carPosition,schoolName);
    Car current = front;
    if(front == null){
      front = newCar;
      return;
    }
      if(front.getCarposition() > carPosition){
        newCar.setNext(current);
        front = newCar;
        return;
      }else if(front.next == null){
      front.setNext(newCar);
      return;
    }
    while(current != null){
      if(current.next == null){
        current.setNext(newCar);
        return;
      }
      if(current.next.getCarposition() > carPosition){
        //inserts newCar before the current car
        newCar.setNext(current.next);
        current.setNext(newCar);
        return;
      }
      current = current.next;
      
    } 
    displayCars();
    }
    
  public void attachCar(Car c){
    attachCar(c.getStopName(),c.getCarposition(),c.getSchoolName());
  }

  public void reorderCars(){
    Car current = front;
    int count = 1;
    if(current == null) return;
    while(current != null){
      current.carPosition = count;
      count++;
      current = current.next;
    }
  }
  
  public boolean findCar(Car car){
    if(car == null) throw new IllegalArgumentException("Car cannot be null");
    Car cur = front;
    while(cur != null){
      if(equalsCar(cur, car)){
        return true;
      }
      cur = cur.next;
    }
    return false;
}

  public  boolean detachCar(Car car) {
    Car cur = front;
    if(cur == null) return false;
    if(equalsCar(cur, car)){
      front = front.next;
      return true;
    }
    while(cur.next != null){
      if(equalsCar(cur.next, car)){
        cur.next = cur.next.next;
        return true;
      }
      cur = cur.next;
    }
    return false;
  
  }

  public boolean equalsCar(Car car1,Car car2){
    if(car1.getCarposition() == car2.getCarposition() && car1.getStopName().equals(car2.getStopName()) && car1.getSchoolName().equals(car2.getSchoolName())){
      return true;
    }
    return false;
  }
  
  // displays the cars in the train
   
  public void displayCars() {
    Car current = front;
    while(current != null){
      System.out.println(current);
      current = current.next;
    }
    }
  
  // merges two trains together
   
  public void  mergeCars(Amtrack train2) {
    while(train2.front != null){
      Car temp = train2.front;
      attachCar(temp);
      train2.detachCar(temp);
    }

  }
  public  void  attachCarToFront(String stopName,int carPosition,String schoolName){
    //write code to create a new car with the details that are given as input
    Car newCar = new Car(stopName, 0, schoolName);
    newCar.setNext(front);
    front = newCar;
  
  }

  public Amtrack reverseTrain() {
    Amtrack reversedTrain = new Amtrack();
    Car cur = front;
    Car stor = reversedTrain.front;
    if(cur == null) return reversedTrain;
    if(cur.next == null){
      reversedTrain.front = cur;
      return reversedTrain;
    }
    while(cur != null){
      Car newCar = new Car(cur.getStopName(), cur.getCarposition(), cur.getSchoolName());
      if(reversedTrain.front == null){
        reversedTrain.front = newCar;
        stor = reversedTrain.front;
      }else{
        newCar.setNext(stor);
        stor = newCar;
      }
      cur = cur.next;
    }
    reversedTrain.front = stor;
    return reversedTrain;
  }


  // given constructor that reads from a file and creates the train
  public Amtrack(String filename) {
    try {
          front =null;
          File myObj = new File(filename);
          Scanner fileReader = new Scanner(myObj);
          while (fileReader.hasNextLine()) {
            String data = fileReader.nextLine();
            String tokens[] = data.split(",");
            attachCar(tokens[0],Integer.parseInt(tokens[1]),tokens[2]);
          }
          //write code to call attach car in iterative manner
        //read each line from the file and process that line before processing next line
          fileReader.close();

        } catch (FileNotFoundException e) {
          System.out.println("An error occurred.");
          e.printStackTrace();
        }
  }
}

  class Car {
    String stopName;
    int carPosition;
    String schoolName;
    Car next;
    Car(){
      this.stopName = "";
      this.carPosition = 0;
      this.schoolName = "";
      //default constructor
    }
    Car(String stopName,int carPosition,String schoolName){
      //regular constructor where you set next to null
      this.stopName = stopName;
      this.carPosition = carPosition;
      this.schoolName = schoolName;
    
    }
    public int getCarposition(){
      return this.carPosition;
    }
    public String getStopName(){
      return this.stopName;
    }
    public String getSchoolName(){
      return this.schoolName;
    }
    public void setNext(Car next){
      this.next = next;
    }
    public String toString() {
      return carPosition+"||"+schoolName+"||"+stopName;
    }
  }
  
  
  public class Main {
    public static void main(String[] args) {
      //write code to create a new train and attach cars to it
      //create a new train object
      Amtrack amtrack = new Amtrack();
      System.out.println("Creating a new train");
      amtrack.attachCar("Boston", 3, "Northeastern University");
      amtrack.attachCar("New York", 5, "Columbia University");
      amtrack.attachCar("Washington", 1, "George Washington University");
      amtrack.attachCar("Martinez", 4, "John F Kennedy University");
      amtrack.attachCar("Oakland", 9, "Northeastern University in Oakland");
      amtrack.attachCar("San Jose", 6, "San Jose State University");
      amtrack.displayCars();
      System.out.println("*******************************");
      System.out.println("Finding a car, should return true");
      System.out.println(amtrack.findCar(new Car("Boston",3,"Northeastern University")));
      System.out.println("Detaching a car");
      amtrack.detachCar(new Car("Boston",3,"Northeastern University"));
      System.out.println("Adding a car to front");
      amtrack.attachCarToFront("Monterey Bay", 0, "Monterey Bay University");
      amtrack.displayCars();
      Amtrack train2 = new Amtrack();
      train2.attachCar("San Diego", 8, "SDSU");
      train2.attachCar("San Franscisco", 2, "SFSU");
      train2.attachCar("Sacramento", 6, "Sac State University");
      train2.attachCar("Los Angeles", 10, "UCLA");
      System.out.println("*******************************");
      System.out.println("Train 2");
      train2.displayCars();
      System.out.println("*******************************");
      System.out.println("Merging train 2 with amtrack");
      amtrack.mergeCars(train2);
      train2.displayCars();
      amtrack.displayCars();
      System.out.println("*******************************");
      System.out.println("Reversing the train");
      amtrack.reverseTrain().displayCars();

     /*  Amtrack sacramentoTrain = new Amtrack("src/main/java/sacramento.txt");
      sacramentoTrain.displayCars();
      Amtrack sanjoseTrain = new Amtrack("src/main/java/sanjose.txt");

      sanjoseTrain.displayCars();
      System.out.println(sacramentoTrain.findCar(new Car("Oakland",6, "Northeastern University in Oakland")));
      sacramentoTrain.detachCar(new Car("Oakland",6,"Northeastern University in Oakland")); 

      //write code for merging both the cars.
      sacramentoTrain.displayCars();
      sacramentoTrain.mergeCars(sanjoseTrain);
      sacramentoTrain.displayCars();

      //code to call display function of the merged train. Only pass the head
      //of the linkedlist
      //code to call reverse function. Pass the merged linkedlist as argument
      Amtrack reversedTrain = sacramentoTrain.reverseTrain();
      reversedTrain.displayCars();
      reversedTrain.detachCar(new Car("Martinez",4, "John F Kennedy University"));

      //code to call display function of the reveresed train. Only pass the
      //head of the linkedlist
      reversedTrain.displayCars(); */
      }
    }

