
// Project #3
// Fall 2025
// Professor Cook
// Sadam Rashid
// CSC 130
// Implementation of Binary Search Tree using Key-Value Pairs



import java.io.*;
import static java.lang.System.out;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;

class KeyValue {
    public int key;
    public String value;
    KeyValue(int key, String value){
        this.key = key;
        this.value = value;
    }
}


class BinarySearchTree{
    private class Node{
    Node left;
    Node right;
    KeyValue data;

    Node(KeyValue item){
        this.data = item;
        this.left = null;
        this.right = null;
    }

    void add(KeyValue insert){
        if(insert.key < this.data.key){
            if(left == null){
                this.left = new Node(insert);
            }
            else{
                left.add(insert);
            }
        }
        if(insert.key > this.data.key){
            if(right == null){
                this.right = new Node(insert);
            }
            else{
                right.add(insert);
            }
        }
    }

    String toASCII(int indent){
        String result = "";
        for(int i = 0; i < indent; i++){
            result += "\t";
        }
        result += "+--- " ;
        result += "(" + this.data.key + ") : " + this.data.value + "\n";

        if(this.left != null){
            result += this.left.toASCII(indent + 1);
        }
        if(this.right != null){
            result += this.right.toASCII(indent + 1);
        }
        return result;
    }

}
    Node root;

    BinarySearchTree(){
        this.root = null;
    }
    String About(){
        String str = "\nWassup Professor Cook.\nHold my (non-alcoholic) beer and watch me cook with this program.\n";
        str += "Oh BTW, its THE ONE, THE ONLY..... Sadam Rashid.\nThe one student who talks to you the most in class.\n";
        return str;
    }

    void Add(KeyValue insert){
        if(this.root == null){
            this.root = new Node(insert);
        }
        else{
            this.root.add(insert);
        }
    }

    String ToASCII(){
        if(this.root == null){
            return "Empty Tree\n";
        }
        else{
            return this.root.toASCII(0);
        }
    }

    String toInfix(){
        if(root == null) return "Empty Tree\n";
        return toInfix(root);
    }
    private String toInfix(BinarySearchTree.Node node){
        if(node == null) return "";
        return toInfix(node.left) + "(" + node.data.key + ") : " + node.data.value + "\n" + toInfix(node.right);
    
    }
}
public class main {
    public static void main(String[] args) {
        BinarySearchTree bst = new BinarySearchTree();
        out.println(bst.About());
        KeyValue kv = new KeyValue(0, "");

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
                    kv.key = Integer.parseInt(line.substring(0, index));
                    kv.value = line.substring(index+1);
                    // out.print("Key: " + kv.key + "\nValue: " + kv.value + "\n");
                }
                else{
                    out.print("No colon found in input string: " + line + "\n");
                }
                // list1.Push(kv); // add each line as a node to the head
                // list2.Enqueue(kv); // Add each line as a node to the tail
                // // out.print("\nadding: " + line);
                bst.Add(new KeyValue(kv.key, kv.value));
                out.print("\nadding: " + line);
            }
            
            out.println("\n" + bst.ToASCII());
            out.println("\n" + bst.toInfix());
        }
        catch (IOException e){
            e.printStackTrace();
        }

    }
}
