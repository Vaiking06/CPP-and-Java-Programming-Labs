import java.util.HashMap;
import java.util.Set;
import java.util.PriorityQueue;
import java.util.Collections;

class map{
	public static void main(String args[]){
		
		class Node{
			int val;
			Node next;
			
			Node(){
				val=0;
				next=null;
			}

			Node(int v){
				val = v;
				next = null;
			}

			Node(int v, Node n){			//We cannot give default parameters in java 
				val = v;			//Hence, constructor pverloading must be used instead.
				next = n;
			}
		}

		Node head = new Node();
		Node temp = head;
		for (int i=1;i<10;i++){
			temp.next = new Node(i);		//creates the linked list with values 0 to 9
			temp = temp.next;
		}
		temp = head;
		while (temp!=null){				//we cannot just give while(temp)
								//condition inside while must ONLY be boolean
			System.out.println("Node value " + temp.val);
			temp = temp.next;
		}

		HashMap<String,Integer> hm = new HashMap<>();

		hm.put("NAND",7400);				//Inserts key value pair "NAND" and 7400
		hm.put("NOR",7402);				
		hm.put("NOT",7404);
		hm.put("AND",7408);
		System.out.println(hm);
		//.put() method is O(1)
		
		hm.put("OR",7432);				//Note that insert inserts at the middle
		hm.put("NAND",7410);				//Updates value of "NAND" to 7410
		System.out.println(hm);

		//We cannot control where a hashmap key value pair is getting inserted.
		//It is out of order.
		
		System.out.println(hm.get("NAND"));		//gets the value of "NAND" and prints it.
		System.out.println(hm.get("XOR"));		//prints null for keys missing in the hashmap.
		//.get() method is O(1)
								
		System.out.println(hm.containsKey("NAND"));     //returns true as the hashmap contains the key "NAND". 
                System.out.println(hm.containsKey("XOR"));	//returns false as the hashmap doesn't contain the key "XOR" 
		//.containsKey() method is O(1)
		
		Set<String> keys = hm.keySet();			//Creates and returns a set containing only the keys in the hashmap
		System.out.println(keys);

		//The above method is useful to iterate through all key value pairs in the map
		//However, order displayed is not under our control
		for (String key: hm.keySet()){
			int val = hm.get(key);
			System.out.println(key + " " + val);
		}

//->		//Priority queues
		//PriorityQueues in java are implemented using binary heaps similar to c++.
		PriorityQueue<Integer> pq = new PriorityQueue<>();
		int ranks[] = {20,50,10,90,70,100,30,40,80,60};	

		for (int val: ranks)
			pq.add(val);				//add is log(n)
								//overall adding all n values is nlog(n)

		while (pq.size()>0){				//Note that loop condition can only be boolean. Not imteger
								//we cannot just give while(pq.size())
			System.out.println(pq.peek());		//peek is O(1)
			pq.remove();				//remove is log(n)
		}						//Overall nlog(n)\

		PriorityQueue<Integer> pq2 = new PriorityQueue<>(Collections.reverseOrder());
		//this pq2 will store the elements in descending order.
	}
}

