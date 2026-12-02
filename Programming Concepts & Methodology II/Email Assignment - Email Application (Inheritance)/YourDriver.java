/*
Name: Sadam Rashid
Date: 2-17-2025
description: Email_Assignment

There are three classes to implement: Document, Email, YourDriver.
Missing any of the classes your grade will be dropped by one letter grade
*/

import java.util.*;
import static java.lang.System.out;
class DocRashid {} // change this name to include your last name
class Document
{
   String content;

   public Document(String content){
      this.content = content;
   }

   public String getText(){
      return content + "\n";
   }
   public void setContent(String content){
      this.content = content;
   }
   public String toString(){
      return content + "\n";
   }
   public int characterCount(){
      return content.length();
   }
   public int countWords(){
      return content.split(" ").length;
   }
   public boolean find(String keyword){
      return content.contains(keyword);
   }
   public int equals(Document d){
      return content.compareTo(d.content);
   }
}
class Email extends Document
{  
   public static String message = "sent emails cannot be modified"; 
   public String sender ;
   public String recipient; 
   Date date = new Date(); // Date of email 
   public String subject ; // email subject
   public String cc; // list of the people to be copied
   boolean isSent; // Specifies if an email has been sent or not
   public Email(String text, String sender,String recipient, String subject, String cc){
      super(text);
      this.sender = sender;
      this.recipient = recipient;
      this.subject = subject;
      this.cc = cc;
      isSent = false;
   }
   
   public void send(){
      isSent = true;
   }               
   public Email forward(String rec, String sender, String cc){
      Email f = new Email(this.getText(), sender, rec, this.subject, cc);
      f.date = new Date();
      f.isSent = true;
      return f ;
   }    
   public boolean getIsSent(){return isSent;}  
   public String getSender(){return sender;}
   public String getRecipient(){return recipient;}
   public String getSubject(){return subject;}
   public String getCc(){return cc;}
   public Date getDate(){return date;} // getDate
   public void setSender(String sender){this.sender = sender;}
   public void setRecipient(String recipient){this.recipient = recipient;}
   public void setSubject(String subject){this.subject = subject;}
   public void setCC(String cc){this.cc = cc;}
   public void editContent(String newText){this.content = newText;}
   public String toString(){
      String body = "Sender: " + sender + "\nRecipient: " + recipient ;
      body += "\nCC: " + cc;
      body += "\nSubject: " + subject + "\nDate: " + date ;
      body += "\nContent:\n" + super.toString(); 
      return body;
   }
   //your code, read the provided documnet before implementing

   
   
   
   
} 

//****************************************************************************************

//uncommnet this driver class once you have implemented the Documnet class and the Email class 
//DO NOT DELETE THIS DRIVER  
   /* 
class EmailDriver
{
    // public Email(String text, String sender,String recipiant, String subject, String cc)
   public static void main(String[] args)
   {
     //creating an Email object
      Email e1 = new Email("Good morning, the exam date has been changed. check the Canvas", "Teacher","All Students","Exam","");
   
      //sending the email
      e1.send();
      
      //disply the details about the email
      System.out.println(e1);
      System.out.println("\n\n");
      
      //searching the email for the email for the word tomorrow
      boolean b = e1.find("tmorrow");
      if(b)
      System.out.println("The word tomorrow was  found in the email");
      else
         System.out.println("The word tomorrow was not found in the email"); 
      

      //displaying just the content(text) of the email
      System.out.println("\nThe content of this email is: " + e1.getText());
      System.out.println();
      //modifying the content of the email
      e1.editContent("bye");
      System.out.println(e1.countWords());
      
      //changing the recipient of the e1 email
      e1.setRecipient("Jose@yahoo.com,Mary@gmail.com");
      System.out.println();
      
      //forwarding the email
      Email forward = e1.forward("Jose", "Ahmad" ,"Bruce");
      System.out.println();
      
      //printing the forwarded email 
      System.out.println("Here is the forwarded message\n");
      System.out.println("forwarded message\n"+ forward);
      System.out.println();
      
      //display the length of the text in the email
      System.out.println("The number of the letters in the email is: " + e1.characterCount());
      
      System.out.println("\n\nDisplaying the email again");
      
      System.out.println(e1);
      
      //***********************************************************************
      //your turn, refer to the provided documnet on the codes you need to write
      
   }
}

*/


/*Must implement this class to get 15 points out of 100. Your driver must be different than
the given one. 
Make sure to call all the methods from the documnet class and the email class

characterCount
countWords
find
equals

*/
public class YourDriver{
   public static void main(String[] args){
      
     // creating an Email object
      Email e1 = new Email("Hello, when will the exam be held?", "Sadam Rashid","Teacher","Exam","");

      // sending the email
      e1.send();

      // display the details about the email
      System.out.println(e1);
      System.out.println("\n\n");

      // searching the email for the email for the word tomorrow
      boolean b = e1.find("when");
      if(b)
         System.out.println("The word 'when' was  found in the email");
      else
         System.out.println("The word 'when' was not found in the email"); 

      out.print("Email word count: " + e1.countWords());      
      // displaying just the content(text) of the email
      System.out.println("\nThe content of this email is: " + e1.getText());
      System.out.println();
      // modifying the content of the email
      e1.editContent("Professor, when will the exam be held?");
      System.out.println(e1.countWords());

      // changing the recipient of the e1 email
      e1.setRecipient("Jose@yahoo.com, Mary@gmail.com");
      System.out.println();

      // forwarding the email
      Email forward = e1.forward("Jose", "Ahmad" ,"Bruce");
      System.out.println();

      // printing the forwarded email 
      System.out.println("Here is the forwarded message\n");
      System.out.println("forwarded message\n"+ forward);
      System.out.println();

      // display the length of the text in the email
      System.out.println("The number of the letters in the email is: " + e1.characterCount());

      System.out.println("\n\nDisplaying the email again");

      System.out.println(e1);

   }

}