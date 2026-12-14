import java.util.ArrayList; 	//imports only ArrayList from java.util
import java.util.Stack; 	//imports Stack
import java.util.ArrayDeque;	//imports ArrayDeque
			    
//we can do import java.util.*; to import everything
//But it is good practice to just import what you want to avoid namespace conflicts.

class vectors{
	public static void main(String args[]){
		
		ArrayList<Integer> list = new ArrayList<>();	//vector<int> list;  new ArrayList<Integer>(); works the same way
								//Note that we cannot initiate arraylist with a particuar size
								//An arraylist always starts with 0 size;
		System.out.println(list + " of size " + list.size());

		//add
		list.add(0);		//list.push_back(0)
		list.add(10);		//list.push_back(10);
		list.add(30);
		list.add(50);
		System.out.println("After adding values");
		System.out.println(list + " of size " + list.size());

		//inserting at index
		list.add(2,20);		//list.insert(list.begin()+2, 20);
		System.out.println("After inserting 20 at index 2");
                System.out.println(list + " of size " + list.size());
		
		//Obtaining Value at an index
		int val = list.get(1);	//int val = list[1]; we cannot directly index into ArrayList in java. We must use functions.
		System.out.println("Value at index 1 is " + val);

		//Modifying value at index
		list.set(4,40);
		System.out.println("After changing value at index 4 from 50 to 40");
                System.out.println(list + " of size " + list.size());

		//removing value at index
		list.remove(2);		//list.erase(list.begin()+2); deletes the value at index 2 and reduces the size of ArrayList by 1.
		System.out.println("After deleting value from index 2");
                System.out.println(list + " of size " + list.size());
		
		//we can have ArrayList of any datatype
		ArrayList<String> list2 = new ArrayList<>();
		list2.add("Hello");
		list2.add("World");
		list2.add("War bye bye bye");

		//we can use loops on ArrayList exactly same as vectors in c++
		for (int i=0;i<list2.size();i++){
			String mystr = list2.get(i);
			System.out.println(mystr);
		}
		
		System.out.println(list2 + " of size " + list2.size());
		System.out.println(list + " of size " + list.size());

		for (int v: list)
			System.out.print(v + " ");
		System.out.println();
		System.out.println(list);

		ArrayList<Integer> A = new ArrayList<Integer>(1);
		System.out.println(A.size());		//will print 0. the .add method will add from 0th index only.
		A.add(1);
		System.out.println(A);

		System.out.println("---------------------------------------------------------------------------------------------");

		//Stacks in java
		Stack<Integer> st = new Stack<>();
		st.push(10);		
		st.push(20);
		st.push(30);				//push will add values to end. Like vector.push_back. Like c++ stack.push(val)
		System.out.println(st);			//prints stack values bottom to top as left to right.
		st.push(40);
		System.out.println(st);

		//To get the st.top() value
		System.out.println(st.peek());

		//To remove top element from stack
		System.out.println(st.pop());		//Unlike c++, the st.pop() function deletes and also returns the top element of stack
		System.out.println(st);

		System.out.println("---------------------------------------------------------------------------------------------");

		//Queues in java
		ArrayDeque<Integer> Que = new ArrayDeque<>();
		Que.addLast(10);
		Que.addLast(20);
		Que.addLast(30);
		System.out.println(Que);
		Que.addLast(40);			//Que.push(40);
		System.out.println(Que);

		//To get the first elemtn of queue
		System.out.println(Que.getFirst());	//cout << Que.front() << endl;
		System.out.println(Que.getLast());	//cout << Que.back() << endl;
		System.out.println(Que);

		//To remove first element;
		System.out.println(Que.removeFirst());	//Cout << Que.front() << endl; Que.pop();
		System.out.println(Que.removeLast());	//We can also remove last element from que.
		System.out.println(Que);

	}
}

