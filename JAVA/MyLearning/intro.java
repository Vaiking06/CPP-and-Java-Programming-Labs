import java.util.*; 						//imports everything from java.util

//Comments can be written same as c++
/*Like this
and this like*/

//It is good practice t just import what you need instead of importing everything.
//The following imports are what we will mostly need.

//import java.util.Scanner;					//to take in inputs
//import java.util.ArrayList;					//Vectors in java
//import java.util.Stack;					//Stacks in java
//import java.util.ArrayDeque;					//Queue in java
		    
/*
To compile this code, type

javac intro.java

This will create a new file called intro.class
Now to run the code type

java intro.java

(or)

java intro
*/

//Your entire java program must be inside a class.
class intro{							//It is a good practice to keep class name same as file name.
								//All your functions must be within the class
	public static void swap(int a, int b){                  //Swap function for testing
        	int temp = a;
        	a = b;
        	b = temp;
	}

	public static void change_array(int[] myarray){		//Function to test array accessing
		myarray[3] = 30;				//Modifies the original array as we pass address of array to the function
		System.out.println("Your array has been changed");
	}

	public static void setvalues(int A[][]){		//Function to set values for a 2D array
		for (int i=0;i<A.length;i++){
			for (int j=0;j<A[i].length;j++){
				A[i][j] = (i+1)*10 + (j+1);
			}
		}
		System.out.println("Your 2d array's values have been set");
	}

	public static void main(String[] args){			//main function. This will be executed after compiling.
		
		Scanner scn = new Scanner(System.in);		//Scanner object scn will be used to get user inputs. 
		
		System.out.print("Hello World"); 		//cout << "Hello World";
		System.out.println("Hello World"); 		//cout << "Hello World" << endl;

		int n = scn.nextInt(); 				//int n; cin >> n;
		String s = scn.nextLine(); 			//String s; getline(cin,s);
		s = scn.next(); 				//cin >> s;

		System.out.println("Your integer " + n + " has been stored"); 	// cout << 'Your integer " << n << " has been stored" <<  endl;

		//for, while, do-while, break and continue are same as c++
		//if, else if, else, switch-case are also same as c++
		
		//There are 8 primitive datatypes. 4 for integers. 2 for floating point numbers. char and bool.
		
		byte i0 = 127; 		//Size 1 byte. Signed 2's complement. Can store numbers in range [-128,127].
		
		short i1; 		//Size 2 bytes. Signed 2's complement. Can store numbers in range [-(2^15),(2^15)-1].
		
		int i2; 		//Same as c++ int. Size 4 bytes. Signed 2's complement. Can store numbers in range [-(2^31),(2^31)-1].
		
		long i3; 		//Size 8 bytes. Signed 2's complement. Can store [-(2^63), (2^63)-1];
		
		char i4 = 65535; 	//Size 2 bytes. Unsigned. Can store ASCII numbers in range [0, (2^16)-1].
		
		float i5; 		//4 bytes
		
		double i6; 		//8 bytes. Better to use double always than float.
		
		boolean i7 = true; 	//true/false. usually size 1 byte.
		
		/*Note: In c++, we have options to pass pointers or refertences to functions. 
		However, in java, there are no pointers o_0.
		we only pass values. Hence, a function to swap values won't work.*/
		
		int a1 = 10;
		int a2 = 20;
		swap(a1,a2); 					//still a1=10 and a2=20. Cannot swap like this.
		System.out.println(a1 + " " + a2);

		//To swap. Keep a and b as global, and call the function. Or just write swap code here itself
		
		int temp = a1;
		a1 = a2;
		a2 = temp;					//Now the values are swapped.	
		System.out.println(a1 + " " + a2);
		
		//Arrays in java. We need to use "new" to create an array in java.
		
		int arr[] = new int[5];				//Creates an array of size 5. Indexed 0 to 4. Initially all values are 0.
		//int[] arr = new int[5]; also works
		arr[1] = 10;					//Note that the array is created in heap.
		arr[2] = 20;					//in cpp, we do int arr[5]; this creates an array in stack.
		arr[4] = 40;

		for (int v: arr)
			System.out.print(v + " ");
		System.out.println();
								//in c++, a function call used to pass pointer to arr[0].
		change_array(arr);				//here, we pass the address of the array when we call function.
						
								//Note that length is not a method in array class.
		for (int i=0;i<arr.length;i++)			//We say arr.length and not arr.length(). Length is a data member of array class.
			System.out.print(arr[i] + " ");		//cout << myarray[i] << " "; 
		System.out.println();				//cout << endl;
		
		//2D Arrays in java

		int arr2d[][] = new int[2][3];			//creates a 2d array with 2 rows and 3 columns.
		//int[][] arr2d = new int[2][3] also works the same way. 

		setvalues(arr2d);

		for (int i=0;i<arr2d.length;i++){
			for (int v: arr2d[i])
				System.out.print(v + " ");
		}
		System.out.println();
		
		int newarr2d[][] = new int[2][];		//this 2d arra has 2 rows. Number of columns can be different fro each row
		newarr2d[0] = new int[5];			//first row has 5 columns
		newarr2d[1] = new int[10];			//second row has 10 columns
	}
}
