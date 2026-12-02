// package Assignment_9;
import static java.lang.System.out;
import java.util.NoSuchElementException;
public class Assignment_9 {
    public static void main(String[] args) {
        LinkedIntList list = new LinkedIntList();
        LinkedIntList list2 = new LinkedIntList();
        list.add(100);
        list.add(-99);
        list.add(77);
        list.add(60);
        list.add(-54);
        list.add(5);
        list.add(0);
        list.add(2);
        

        list2.add(1);
        list2.add(1);
        list2.add(1);
        list2.add(3);
        list2.add(3);
        list2.add(7);
        list2.add(6);
        list2.add(15);
        list2.add(15);
        list2.add(23);
        list2.add(23);
        list2.add(23);
        list2.add(40);
        list2.add(40);
        // out.print(list2);

        out.println("before");
        list.printData();
        // 1
        list.set(2, 100);
        out.print("1. "); list.printData();

        // 2 
        out.println("2. " + list.min());

        //3 
        out.println("3. " + list.isSorted());

        // 4
        out.println("4. " + list.lastIndexOf(54));

        // 5
        out.println("5. " + list2.countDuplicates());

        // 6
        out.println("6. " + list2.hasTwoConsecutive());

        // 7
        out.println("7. " + list2.deleteBack());

        // 8 
        out.print("8. Doesn't exist\n");

        // 9 
        out.print("9. ") ; list.stutter();
        list.printData();

        // 10 
        // list2.printData();
        out.print("10. ") ; list2.compress(3);
        list2.printData();

        // 11 
        out.print("11. Doesn't Exist\n"); ; 

        // 12
        out.print("12. ") ;
        list.split();

        // out.println("After");
        list.printData();

        LinkedIntList test = new LinkedIntList();
        test.add(1);
        test.add(2);
        test.add(3);
        test.add(4);
        out.println("\n\nTest list: \n");
        test.printData();
    }
}






class LinkedIntList{

    private ListNode front;

    LinkedIntList(){
    front =null;

    }
    public void add(int n){
        ListNode cur = new ListNode(n);
        cur.next=front;
        front =cur;
    }
    public void printData(){
        String msg = "";
        ListNode temp = front;
        while(temp != null){
            if(temp.next != null){
                msg += temp.val + " -> ";
            }
            else msg += temp.val ;
            temp = temp.next;
        }
        
        out.println(msg);
    } 


    // LinkedIntList methods will go below here for this assignment
    
    // 1.   Write a method called set that accepts an index and a value 
    //      and sets the list's element at that index to have the given value. 
    //      You may assume that the index is between 0 (inclusive) and the size of the list (exclusive).
    public void set(int index, int value){
        ListNode cur = front;

        for(int i = 0; i < index; i++){
            cur = cur.next;
            // out.println(index);
        }
        cur.val = value;
        // front = cur;
    }

    // 2:   min Question : Write a method min that returns the minimum value
    //      in a list of integers. If the list is empty, it should throw a NoSuchElementException.
    //      Assume that you are adding this method to the LinkedIntList class
    // public int min(){
    //     if(front == null){
    //         throw new NoSuchElementException("List is empty");  
    //     }
    //     ListNode cur = front;
    //     int min = front.val;
    //     while(cur != null){
    //         if(cur.val < min) min = cur.val;
    //         cur = cur.next;
    //     }
    //     return min;
    // }

    // using recursion
    public int min(){
        if(front == null){
            throw new NoSuchElementException("List is empty");  
        }
        else{
            ListNode cur = front;
            int min = front.val;
            return min(cur, min);
        }
    }
    public int min(ListNode cur, int min){
        if(cur == null) return min;
        else{
            if(cur.val < min) min = cur.val;
        }
        cur = cur.next;
        return min(cur, min);
    }

    // 3.   isSorted Question : Write a method isSorted that returns true if the
    //      list is in sorted (nondecreasing) order and returns false otherwise. An empty list is
    //      considered to be sorted. 
    public boolean isSorted(){
        if(front == null) return true;
        ListNode cur = front ; 
        while(cur.next != null){
            if(cur.val > cur.next.val) return false;
            cur = cur.next;
        }
        return true;
    }

    // 4.   lastIndexOf Question : Write a method lastIndexOf that accepts an
    //      integer value as a parameter and that returns the index in the list of the last occurrence
    //      of that value, or -1 if the value is not found in the list. For example, if a variable list
    //      stores the following sequence of values, then the call of list.lastIndexOf(18) should
    //      return 6 because that is the index of the last occurrence of 18: [1, 18, 2, 7, 18, 39, 18,
    //      40] If the call had instead been list.lastIndexOf(3) , the method would return -1 because
    //      3 does not appear in the list.

    public int lastIndexOf(int n){
        ListNode cur = front;
        int index = 0;
        while(cur != null){
            index++;
            if(cur.val == n) return index;
            cur = cur.next;
        }
        return -1;
    }
    /*  5.  countDuplicates Question : Write a method countDuplicates that
            returns the number of duplicates in a sorted list. The list will be in sorted order, so all of
            the duplicates will be grouped together. For example, if a variable list stores the
            sequence of values below, the call of list.countDuplicates() should return 7 because
            there are 2 duplicates of 1, 1 duplicate of 3, 1 duplicate of 15, 2 duplicates of 23 and 1
            duplicate of 40: [1, 1, 1, 3, 3, 6, 9, 15, 15, 23, 23, 23, 40, 40] Remember that you may
            assume that the list is in sorted order, so any duplicates would occur consecutively. 
    */
    public int countDuplicates(){
        ListNode cur = front;
        int count = 0;
        int prev = cur.val;
        while(cur.next != null){
            if(prev == cur.next.val){
                count++;
                cur = cur.next;
            }
            else {
                cur = cur.next;
                prev = cur.val;
            }
            
        }
        return count;
    }

    /*  6. Write a method hasTwoConsecutive that returns whether or not a list of integers 
    has two adjacent numbers that are consecutive integers ( true if such a pair exists and 
    false otherwise). For example, if a variable list stores the following sequence of values,
    then the call list.hasTwoConsecutive() should return true because the list contains 
    the adjacent numbers (7, 8) which are a pair of consecutive numbers: [1, 18, 2, 7, 8, 
    39, 18, 40] If the list had stored the following sequence of values, then the method 
    should return false : [1, 18, 17, 2, 7, 39, 18, 40, 8] This sequence contains some pairs
    of numbers that could represent consecutive integers (e.g., 1 and 2, 7 and 8, 39 and 40), 
    but those pairs of numbers are not adjacent in the sequence. The list also has a pair of 
    adjacent numbers (18, 17) that are not in the right order to be considered consecutive.
     */

    public boolean hasTwoConsecutive(){
        ListNode cur = front ;
        // checks to make sure there is more than 1 node in the list
        if(cur == null || cur.next == null) return false;
        int prev = cur.val;
        while(cur.next != null){
            // out.print(prev + " " + cur.next.val + "\n");
            if(prev + 1 == cur.next.val) return true;
            cur = cur.next;
            prev = cur.val;
        }
        return false;
    }

    /* 7.   Write a method deleteBack that deletes the last value (the value at the back 
            of the list) and returns the deleted value. If the list is empty, your method should 
            throw a NoSuchElementException .
     */
    public int deleteBack(){
        if(front == null) throw new NoSuchElementException();
        ListNode cur = front ;
        int val = 99;
        while(cur.next != null){
            
            if(cur.next.next == null) {
                //out.println("inside if statement");
                val = cur.next.val;
                cur.next = null; 
            }
            else cur = cur.next;
        }
        // front = cur;
        return val;
    }

    /* 9.   Write a method stutter that doubles the size of a list by replacing every 
            integer in the list with two of that integer. For example, suppose a variable list 
            stores the following sequence of integers: [1, 8, 19, 4, 17] After a call 
            of list.stutter() , it should store the following sequence of integers: 
            [1, 1, 8, 8, 19, 19, 4, 4, 17, 17]
     */
    public void stutter(){
        ListNode cur = front;
        ListNode temp ;
        while(cur != null){
            temp = new ListNode(cur.val);
            temp.next = cur.next;
            cur.next = temp;
            cur = cur.next.next;
        }
    }

    /* 10.  Write a method compress that could be added to the LinkedIntList class, 
            that accepts an integer n representing a "compression factor" and replaces every
            n elements with a single element whose data value is the sum of those n nodes. 
            Suppose a LinkedIntList variable named list stores the following values:
            [2, 4, 18, 1, 30, -4, 5, 58, 21, 13, 19, 27] If you made the call of list.compress(2);
            , the list would replace every two elements with a single element 
            (2 + 4 = 6, 18 + 1 = 19, 30 + (-4) = 26, ...), storing the following elements:
            [6, 19, 26, 63, 34, 46] If you then followed this with a second call of 
            list.compress(3); , the list would replace every three elements with a single element
            (6 + 19 + 26 = 51, 63 + 34 + 46 = 143), storing the following elements: [51, 143] 
            If the list's size is not an even multiple of n , whatever elements are left over 
            at the end are compressed into one node. For example, the original list 
            on this page contains 12 elements, so if you made a call on it of list.compress(5);,
            the list would compress every five elements, (2 + 4 + 18 + 1 + 30 = 55, -4 + 5 + 58
            + 21 + 13 = 93), with the last two leftover elements compressing into a final third
            element (19 + 27 = 46), resulting in the following list: [55, 93, 46]
            If n is greater than or equal to the list size, the entire list compresses into a single element.
            If the list is empty, the result after the call is empty regardless of what factor n is passed. 
            You may assume that the value passed for n is >= 1. For full credit, you may not create any new 
            ListNode objects, though you may have as many ListNode variables as you like. For full credit, 
            your solution must also run in O( n ) time. 
    */

    public void compress(int n){
        // n = 4
        ListNode cur = front;
        int i = 0;
        if(n == 1) return;
        while(cur.next != null){
            i++;
            if(cur.next == null || n < 1) throw new IllegalArgumentException();
            cur.val += cur.next.val;
            if(cur.next.next != null){
                cur.next = cur.next.next;
            }
            else cur.next = null;
            if(i % (n -1) == 0) cur = cur.next;
        }
    }

    /* 12.  Write a method split that rearranges the elements of a list so that all of the 
            negative values appear before all of the non-negatives. For example, suppose a variable 
            list stores the following sequence of values: [8, 7, -4, 19, 0, 43, -8, -7, 2] The call 
            of list.split(); should rearrange the list to put the negatives first. One possible 
            arrangement would be the following: [-4, -8, -7, 8, 7, 19, 0, 43, 2] But it matters only 
            that the negatives appear before the non-negatives. So this is only one possible solution. 
            Another legal solution would be to rearrange the values this way: [-7, -8, -4, 2, 43, 0, 19, 7, 8] 
            You are not allowed to swap data fields or to create any new nodes to solve this problem; you must 
            rearrange the list by rearranging the links of the list. You also may not use auxiliary structures 
            like arrays, ArrayLists, stacks, queues, etc, to solve this problem. 
    */

    public void split(){
            ListNode cur = front;
            ListNode neg = null;
            ListNode pos = null;
            ListNode value = null;
            if(cur.next == null) return;
            while(cur != null){
                value = cur;
                cur = cur.next;
                value.next = null;
                if(value.val < 0){
                    if(neg == null){
                        neg = value;
                    }
                    else{
                        ListNode temp = neg;
                        while(temp.next != null){
                            temp = temp.next;
                        }
                        temp.next = value;
                    }
                }
                else{
                    if(pos == null){
                        pos = value;
                    }
                    else{
                        ListNode temp = pos;
                        while(temp.next != null){
                            temp = temp.next;
                        }
                        temp.next = value;
                    }
                    
                    
                }
            }
            ListNode.printData(pos);
            while(neg != null){
                if(neg.next == null){
                    neg.next = pos;
                    // pos = null;
                    pos = pos.next;
                    
                }
                neg = neg.next;
            }
            if(neg != null && pos != null){
                ListNode temp = neg;
                while(temp.next != null){
                    temp = temp.next;
                }
                temp.next = pos;
                front = neg;
            }
    }
}


class ListNode {
    public int val ;
    public ListNode next;
    // ListNode(){
    //     this.val = null; 
    //     this.next = null;
    // }
    ListNode(int val){
        this.val = val ;
        this.next = null ;
    }

    ListNode(int val, ListNode next){
        this.val = val;
        this.next = next ;
    }
    public static void printData(ListNode front){
        String msg = "";
        ListNode temp = front;
        while(temp != null){
            if(temp.next == null){
                msg += temp.val ;
            }
            else msg += temp.val + " -> ";
            msg += temp.val + " -> ";
            temp = temp.next;
        }
        System.out.println(msg);
    } 
}