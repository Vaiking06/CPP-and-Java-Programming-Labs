import java.util.Scanner;

class mystrings{
	public static void main(String args[]){
		Scanner scn = new Scanner(System.in);

		String s1 = scn.nextLine();			//string s1; getline(cin,s1);
		String s2 = scn.next();				//string s1; cin >> s1;

		System.out.println(s1);
		System.out.println(s1.length());		//length is a method of the string class

		//Note that strings in java are not just character arrays

		for (int i=0;i<s1.length();i++){
			char ch = s1.charAt(i);			//char ch = s1[i]; We cannot directly index into String. Use charAt(i) function.
			System.out.println(ch);
		}
		
		/*Strings in java are similar to that in python. Strings are immutable
		In C, string is a character array.
		We can set array[i] to some new character, and that will change that character in the string
		In C++, similarly we can do s[i] = 'x' and it will change the character at that index
		However, we cannot change the characters of a string in java. Once set, it can't be modified
		To modify like that, there is another class called string builder.*/

		
//->		//Substrings
		
		//In c++, substring function took start index and size of substring as parameters.

		String s = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
		System.out.println(s.substring(1,3));		//substring method takes start index and end index as parameters.
		System.out.println(s.substring(0,8));		//It goes from start index till before end index. Similar to python
		System.out.println(s.substring(1,1));		//Gives an empty string
		
		//System.out.println(s.substring(5,4)); gives exception
		//s.substring(0,26) works but s.substring(0,27) gives index out of range exception
		
		//The substring method takes 2 parameters. 2nd parameter is optional. Its default value is s.length

		System.out.println(s.substring(1));		//prints from B till end which is Z.

		//Write a program to print all substrings of a given string
		String mystr = "Hello";
		for (int i=0;i<mystr.length();i++){
			for (int j=i+1;j<=mystr.length();j++)
				System.out.println(mystr.substring(i,j));
		}


//->		//String concatenation (addition)

		s1 = "This like";
		s2 = "and like this";
		String s3 = s1 + " " + s2;			//can add just like that
		System.out.println(s3);		
		
//->		//Adding characters and integers;

		s3 = s3 + 'x';					//Adds x at end of s3 and stores it in new string named s3
		s3 = 'x' + s3;					//Adds x at beginning of s3 and stores it in new string named
		s3 += 'y';					//adds y at end of s3 and stores it in new string named s3
								//in python, += used to add to end of same string
								//here, it adds and creates new string
		s3 += 18;					//Converts 18 to string and adds it at end of s3
		System.out.println(s3);

		System.out.println("hello" + 10 + 20);		//prints hello1020 as evaluation is done left to right.
								//First hello is added with 10. Becomes hello10. Then 20 is added.
		System.out.println(10 + 20 + "hello");		//prints 30hello.
								//First 10 is added with 20. Then the result is added to hello.
		System.out.println("hello" + (10+20));		//prints hello30


//->		//Split function in strings
		
		String tosplit = "abc def ghi jkl mno";
		String parts[] = tosplit.split(" ");		//Split function takes 2 parameters.
								//String to split at, max size of returned array.
								//The size of returned array can limit the number of splits to size-1.
		for (int i=0;i<parts.length;i++)
			System.out.println(parts[i]);

		String parts2[] = tosplit.split(" ",3);		//parts 2 will be of size 3
		for (int i=0;i<parts2.length;i++)
                        System.out.println(parts2[i]);

		String parts3[] = tosplit.split(" def ",5);	//Max array size if 5. However only 1 split happens. So parts3 is of size 2.
		for (int i=0;i<parts3.length;i++)
                        System.out.println(parts3[i]);

//->		//Concept of string interning
		
		String x1 = "hello";

		/*First string x1 is created. An intern pool in there in the heap.
		Creating x1="hello" first goes and checks of there already exists some "hello" in intern pool.
		There is no "hello" already.
		Hence it creates a new string object "hello" in the intern pool in the heap. 
		This object will use something like a character array ['h','e','l','l','o','\0']
		The address of this "hello" from intern pool is stored in the stack. 
		This address from stack is accessed when we use x1.*/

		String x2 = "hello";

		/*x2 = "hello". Intern pool is checked. There is already a "hello" object in the pool.
		Hence, same address is brought into stack. x2 will access this address from stack.
		Interning is hence a concept used to optimise space usage.
		Interning basically means sharing of memory*/

		/*In java, we really cannot get the pointer to or address of a variable.
		However, the below method gets something similar to address*/

		System.out.println(x1 + " x1 " + System.identityHashCode(x1));
		System.out.println(x2 + " x2 " + System.identityHashCode(x2));	//Note that x1 and x2 have same hashcodes
		x1=x1+'k';
		System.out.println(x1 + " x1 " + System.identityHashCode(x1));	//now x1 has different hashcode
                System.out.println(x2 + " x2 " + System.identityHashCode(x2));	//only x1 has been modified. not x2.

		String x3 = new String("hello");				//x3 will definitely have new hashcode
		System.out.println(x3 + " x3 " + System.identityHashCode(x3));

		/*x3 = new String("hello") will always create a new string object "hello".
		This object will be stored in a new address in the heap. That address is accesed from stack when using x3.
		However, as there is already a "hello" string existing, this new object will still be using the same character array.
		But this is still a new object.*/

		String x4 = "hell";
		System.out.println(x4 + " x4 " + System.identityHashCode(x4));
		x4 = x4 + 'o';
		System.out.println(x4 + " x4 " + System.identityHashCode(x4));	//even though x4 is now "hello", it has different hashcode.

		
//->		//String comparison
		boolean result;
		x1 = "hello";
		x2 = "hello";
		result = (x1==x2);						//results true
		System.out.println("x1==x2: " + result);
		result = (x1==x3);						//results false
		System.out.println("x1==x3: " + result);
		
		/*The == operator compares addresses (System.identityHashCode() value)
		Hence, it is not appropriate to use == to check is 2 strings are equal.
		To compare 2 strings, we use the equals method*/
		
		result = x1.equals(x2);
		System.out.println("x1.equals(x2) " + result);
		result = x1.equals(x3);
		System.out.println("x1.equals(x3) " + result);			//Both results true
		result = x1.equals(x4);
		System.out.println("x1.equals(x4) " + result);			//Also gives true
		
		/* equals method first checks the addresses of the given strings. 
		If addresses are same, it directly return true.
		If not, it checks both strings character by character for equality.
		Finally it results true if all characters match for both strings.*/
		
		//We can say .equals() method results true when hashCode() is same. (Not System.identityHashCode())
		
		System.out.println("code for x1: " + x1.hashCode());
		System.out.println("code for x2: " + x2.hashCode());
		System.out.println("code for x3: " + x3.hashCode());
		System.out.println("code for x4: " + x4.hashCode());
		
//->		//Immutability of strings
		
		/* We can say that reference is mutable, but instance is not.*/
		
		String y1 = "idk";
		String y2 = "idk";
		
		//both y1 and y2 have same addresses and point to same instance
		
		y2 = "bye";
		
		//now, y2 has been made to point to a new instance "bye". y1 still points to "idk" instance
		//The "idk" instance cannot be changed. SImilary "bye" instance cannot be changed.
		//Variables pointing to them can be changed (by making them point to other instances)
		
		y1 = y1 + "idk";
		
		//now y1 will point to a new instance "idkidk"; the previous instance "idk" has not been changed. 
		
		/*Strings are immutable because of interning
		say x1 = "hello" and x2 = "hello" are 2 strings we created.
		if we do something like x1.setchar(1,'d') to change x1 to hdllo,
		Then x2 will also become hdllo. We dont want that to happen.
		That is why there is no setchar function, and strings remain immutable*/
		
		//Immutability reduces perfoormance by a lot
		
		String numbers = "";
		for (int i=0;i<100000;i++){
			numbers+=i;
		}			
		System.out.println("loop is over");	//for loop until 10^5
		
		/*The above loop is not O(n).
		It is O(n^2) because of immutability.
		Everytime you add to the string, 
		it creates a new instance by copying all characacters of current string one by one,
		O(1+2+3+4+...9) = O(n(n+1)/2) = O(n^2);
		and then copies your integer at the last.
		
		Hence, Immutability is done to optimise space
		But it can result in poor performance with respect to time complexity*/


//->		//StringBuilder
		//StringBuilder is the datatype to store mutable strings

                StringBuilder sb = new StringBuilder("hello");
                System.out.println(sb);

                char ch = sb.charAt(0);                 //ch = sb[0]
                System.out.println(ch);
                System.out.println(sb);

                sb.setCharAt(0,'C');                    //sb[0] = 'C';
                System.out.println(sb);

                sb.insert(3,'u');                       //Insert 'u' at index 3. we can insert character/string/integer
                System.out.println(sb);

                sb.deleteCharAt(3);                     //deletes character at index 3
                System.out.println(sb);

                sb.append('n');                         //Adds 'n' to the end of the string. we can append character/string/integer
                System.out.println(sb);

                sb.delete(2,4);                         //deletes the substring sb.substring(2,4);
                System.out.println(sb);

                System.out.println(sb.length());        //length of the string

                //StringBuilder doesnot deteriorate performance.

                StringBuilder ns = new StringBuilder("");
                for (int i=0;i<10000000;i++){
                        ns.append(i);
                }
                System.out.println("loop is over");	//for loop until 10^7

		//notice that this loop until 10^7b ends faster than that loop till 10^5.
		//That loop was already slow for 10^5. Till 10^7 it will be 100 times slower.
	
	}
}
