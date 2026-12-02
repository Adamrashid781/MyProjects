import java.util.*;
import java.io.*;
import static java.lang.System.out;


public class main {
    public static void main(String[] args) {

        UnitTest();

        // Scanner scan = new Scanner(System.in);
        LinkedList list1 = new LinkedList();
        LinkedList list2 = new LinkedList();
        out.println(list1.About());

        // Reading the file data 
        String filename1 = "Fall 2025 Test Files/california.txt";
        String filename2 = "Fall 2025 Test Files/halloween calories.txt";
        String filename3 = "Fall 2025 Test Files/california.txt";
        try(BufferedReader br = new BufferedReader(new FileReader(filename3))){
            String line;
            while((line = br.readLine()) != null){
                list1.AddHead(line); // add each line as a node to the head
                list2.AddTail(line); // Add each line as a node to the tail
                // out.print("\nadding: " + line);
            }
        }
        catch (IOException e){
            e.printStackTrace();
        }
        out.println(list1.ToList());
        out.println(list2.ToList());



        // out.println("Is list1 empty? " + list1.HeadIsEmpty());
        // out.println("Is list2 empty? " + list2.TailIsEmpty());


        

        // out.println("Is list1 empty? " + list1.HeadIsEmpty());
        // out.println("Is list2 empty? " + list2.TailIsEmpty());
        
        //out.println(list2.ToList());


    }
    static void UnitTest(){
        // Testing the LinkedList class methods

        LinkedList list1 = new LinkedList();
        LinkedList list2 = new LinkedList();

        // Adding data to head to test 
        // out.print("Adding data to head to test \n");
        list1.AddHead("Node 1");
        list1.AddHead("Node 2");
        list1.AddHead("Node 3");
        list1.AddHead("Node 4");
        // out.println(list1.ToList());
        

        // // Adding data to tail to test
        // out.print("Adding data to tail to test \n");
        list2.AddTail("Node 5");
        list2.AddTail("Node 6");
        list2.AddTail("Node 7");
        list2.AddTail("Node 8");
        //out.println(list2.ToList());

        if(!list2.HeadIsEmpty()){
            out.print("Passed HeadIsEmpty test\n");
        }
        else{
            out.print("Failed HeadIsEmpty test\n");
        }
        if(!list2.TailIsEmpty()){
            out.print("Passed TailIsEmpty test\n");
        }
        else{
            out.print("Failed TailIsEmpty test\n");
        }
        if(list2.ToList().equals("1: Node 5 \n2: Node 6 \n3: Node 7 \n4: Node 8 \n")){
            out.print("Passed ToList test\n");
        }
        else{
            out.print("Failed ToList test\n");
        }
    }
}


class Node{
    // Data members
    public String data;
    public Node next;
    // constructor
    Node(String data){
        this.data = data;
        this.next = null;
    }
    // Overloaded constructor
    Node(String data, Node next){
        this.data = data;
        this.next = next;
    }

    
}

class LinkedList{
    private Node head;
    private Node tail;


    // constructor - return and modify it 
    LinkedList(){
        this.head = null;
        this.tail = null;
    }

    // Methods
    String About(){
        String str = "\nWassup Professor Cook.\nHold my (non-alcoholic) beer and watch me cook with this program.\n";
        str += "Oh BTW, its THE ONE, THE ONLY..... Sadam Rashid.\nThe one student who talks to you the most in class.\n";
        return str;
    }

    // Add data to the head of the Node
    void AddHead(String data){
        Node temp = new Node(data);
        // Node cur = head;
        if(head == null){
            this.head = temp;
            this.tail = temp;
        }
        else{
            temp.next = this.head; // Link the new node to the head
            this.head = temp;  // Update the head to the new node
        }
    }

    // Add data to tail of Node, this will like be the head but in reverse order
    void AddTail(String data){
        //out.print("Inside AddTail\n");
        Node temp = new Node(data);
        if(tail == null){
            this.tail = temp;
            this.head = temp;
        }
        else{
            this.tail.next = temp; // Link the old tail to the new node
            this.tail = temp; // The new node becomes the tail
        }
        
    }

    // Check if the list is empty and return a boolean value
    Boolean HeadIsEmpty(){
        return this.head == null;
    }
    Boolean TailIsEmpty(){
        return this.tail == null;
    }


    // Print the linked list
    String ToList(){
        String str = "";
        // out.println("in ToList function");
        if(this.head == null && this.tail == null){
            return "The list is empty";
        }
        Node cur = this.head;
        // Node tailCur = this.tail;
        int count = 1;
        
        if(cur.next != null){
            // str += "Head to Tail: \n";
            while(cur != null){
                str += count + ": " + cur.data + " \n";
                count++;
                cur = cur.next;
            }
        }
        
        // if(tailCur.next != null){
        //     count = 1;
        //     out.print("\nwe are here!\n");
        //     str += "\nTail to Head: \n";
        //     while(tailCur != null){
        //         str += count + ": " + tailCur.data + " ";
        //         count++;
        //         tailCur = tailCur.next;
        //     }      
        // }

        return str;
    }
}