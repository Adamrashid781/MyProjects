// Project #2
// Fall 2025
// Professor Cook
// Sadam Rashid
// CSC 130
// Proper Stack and Queue Implementation using Linked List



import java.io.*;
import static java.lang.System.out;


// KeyValue Class ##################################################################################################################################################################
class KeyValue {
    public String key;
    public String value;
    KeyValue(String key, String value){
        this.key = key;
        this.value = value;
    }
}

// Node class ################################################################################################################################################################
class Node {
    // Data members
    public Node next;
    public String key; // Key Value
    public String value;  // The value / description of the item associated with the key
    // constructor to handle string input in "key:value" format
    Node(String data){
        int index = data.indexOf(':');
        if(index != -1){
            key = data.substring(0, index);
            value = data.substring(index+1);
            //out.print("Key: " + key + "\nValue: " + value + "\n");
        }
        else{
            out.print("No colon found in input string: " + data + "\n");
        }
        this.next = null;
    }
    // Overloaded constructor
    Node(String key, String value){
        this.key = key;
        this.value = value;
    }

    
}

// Linked List class ########################################################################################################################################################
class MyLinkedList{
    private Node head;
    private Node tail;
    // KeyValue item;


    // constructor - return and modify it 
    MyLinkedList(){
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

        if(head == null){
            this.head = temp;
            this.tail = temp;
        }
        else{
            temp.next = this.head; // Link the new node to the head
            this.head = temp;  // Update the head to the new node
        }
        // out.print("Key: " + temp.key + "\nValue: " + temp.value + "\n");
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
    void AddHead(KeyValue item){
        // item.key
        // item.value
        Node temp = new Node(item.key, item.value); 
        if(head == null){
            this.head = temp;
            this.tail = temp;
        }
        else{
            temp.next = this.head;
            this.head = temp;
        }
    }
    void AddTail(KeyValue item){
        // item.key
        // item.value
        Node temp = new Node(item.key, item.value);
        if(tail == null){
            this.tail = temp;
            this.head = temp;
        }
        else{
            this.tail.next = temp;
            this.tail = temp;
        }
    }

    KeyValue RemoveHead(){
        // remove from head and return the KeyValue item
        KeyValue result ;
        if(this.head == null){
            result = null;
        }
        else if(this.head == this.tail){
            result = new KeyValue(head.key, head.value);
            this.head = null;
            this.tail = null;
        }
        else{
            result = new KeyValue(head.key, head.value);
            this.head = this.head.next;
            
        }
        return result;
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
                str += count + ". Key: " + cur.key + " \nValue: " + cur.value + " \n";
                count++;
                cur = cur.next;
            }
        }
        return str;
    }
}

class Stack{
    private MyLinkedList list = new MyLinkedList();
    Stack(){};
    void Push(KeyValue item){
        list.AddHead(item);
    }
    KeyValue Pop(){
        return list.RemoveHead(); 
    }
    Boolean IsEmpty(){
        return list.HeadIsEmpty();
    }
    String ToList(){
        return list.ToList();
    }
}

class Queue{
    private MyLinkedList list = new MyLinkedList();
    Queue(){};

    void Enqueue(KeyValue item){
        list.AddTail(item);
    }
    KeyValue Dequeue(){
        return list.RemoveHead();
    }
    Boolean IsEmpty(){
        return list.HeadIsEmpty();
    }
    String ToList(){
        return list.ToList();
    }
}

// Main class #################################################################################################################################################################
public class main {
    public static void main(String[] args){

        //UnitTest();
        Stack list1 = new Stack();
        Queue list2 = new Queue();
        MyLinkedList me = new MyLinkedList();
        KeyValue kv = new KeyValue("", "");
        
        out.println(me.About());

        // Reading the file data 
        String filename1 = "Fall 2025 Test Files/california.txt";
        String filename2 = "Fall 2025 Test Files/halloween calories.txt";
        String filename3 = "Fall 2025 Test Files/california.txt";
        String filename4 = "Fall 2025 Test Files/Personal_Test.txt";
        try(BufferedReader br = new BufferedReader(new FileReader(filename4))){
            String line = "";
            int index;
            while((line = br.readLine()) != null){
                index = line.indexOf(':');
                if(index != -1){
                    kv.key = line.substring(0, index);
                    kv.value = line.substring(index+1);
                    // out.print("Key: " + kv.key + "\nValue: " + kv.value + "\n");
                }
                else{
                    out.print("No colon found in input string: " + line + "\n");
                }
                list1.Push(kv); // add each line as a node to the head
                list2.Enqueue(kv); // Add each line as a node to the tail
                // out.print("\nadding: " + line);
                }
            
                
            }
        catch (IOException e){
            e.printStackTrace();
        }
        out.println("Stack: \n" + list1.ToList());
        out.println("Queue: \n" + list2.ToList());

        out.println("\nDe Stacking: \n");
        while(!list1.IsEmpty()){
            kv = list1.Pop();
            out.println("Key: " + kv.key + " \nValue: " + kv.value );
        }

        out.println("\nDe Queuing: \n" );
        while(!list2.IsEmpty()){
            kv = list2.Dequeue();
            out.println("Key: " + kv.key + " \nValue: " + kv.value );
        }
    }


    static void UnitTest(){
        // Testing the LinkedList class methods

        MyLinkedList list1 = new MyLinkedList();
        MyLinkedList list2 = new MyLinkedList();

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

