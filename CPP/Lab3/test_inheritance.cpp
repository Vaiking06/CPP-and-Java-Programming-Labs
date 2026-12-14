#include<bits/stdc++.h>
using namespace std;

class college{
	private:
		string name;
		string location;
		int capacity;
	public:
		college* next;
		college(string n, string l, int cap){
			name = n;
			location = l;
			capacity = cap;
		}
		
		void setname(string x){
			name = x;
		}
		
		void setloc(string x){
			location = x;
		}
		
		void setcap(int n){
			capacity = n;
		}
		
		string getname(){
			return name;
		}
		
		string getloc(){
			return location;
		}
		
		int getcap(){
			return capacity;
		}
};

class Engineering_College: public college{
	private:
		int number_of_jilo;
	public:
		Engineering_College(string n, string l, int cap, int jilo): college(n,l,cap){
			number_of_jilo = jilo;
		}
		
		int getnum(){
			return number_of_jilo;
		}
		
		void print_college(){
			cout << getname() << " " << getloc() << " " << getcap() << " " << getnum() << endl;
		}
};

int main(){
	Engineering_College* IIITB = new Engineering_College("IIITB" , "Bangalore", 2000, 500);
	IIITB->getnum();
	college* temp = IIITB;
	temp->getnum();
	college* IIT = new college("IIT Bombay", "Mumbai", 10000);
	IIT->next = IIITB;
	IIITB->next = IIT;
	return 0;
}
	



