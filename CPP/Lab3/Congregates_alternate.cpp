#include<iostream>
#include<vector>
using namespace std;

class Event {								//An Event class in a linked list form
	private:					
		string name;						//It stores the name of the Event
		int start;						//Its start time
		int end;						//Its end time
		Event *next;						//Pointer to next Event
	public:
		Event(string Name, int Start, int End){			//Function to create a new event object
			name = Name;
			start = Start;
			end = End;
			next = NULL;
		}
		
		bool compare_name(string x){
			return (name==x);
		}
		
		int getstart(){
			return start;
		}
		
		int getend(){
			return end;
		}
		
		Event* getnext(){
			return next;
		}
		
		void setnext(Event* x){
			next = x;
		}
		
		string getname(){
			return name;
		}
		
};

class Day {								//A day class
	private:
		int number_of_events;					//It stores number of events in the day
		//vector<int> hours = vector<int>(24);			
		int hours[24];						//An array of hours where hours[i] will be 1 if the slot is occupied
		Event *sport;						//A linked list of Events in that day
	public:
		Day(){							//Function to create a new day object
			number_of_events = 0;
			sport = NULL;
		}
		
		bool isfilled(int s, int e){
			for (int i=s;i<e;i++){
				if (hours[i]==1)
					return true;
			}
			return false;
		}
		
		void sethours(int s, int e, int v){
			for (int i=s;i<e;i++)
				hours[i]=v;
		}
		
		void incn(){
			number_of_events++;
		}
		
		void decn(){
			number_of_events--;
		}
		
		int getn(){
			return number_of_events;
		}
		
		Event* getsport(){
			return sport;
		}
		
		void setsport(Event* x){
			sport = x;
		}
};

struct Month{
	int y, m;
	vector <Day*> Calendar = vector<Day*>(32);
	Month* next;
};

class Venue {								//A Venue class in a linked list format
	private:
		string name;						//It stores the name of the Venue
		int number_of_events;					//Number of events organised in the venue in the entire month
		int capacity;						//Capacity of the Venue
		string location;					//Location of the Venue
		//vector<Day*> calendar = vector<Day*>(32);		
		Month* calendar;					//An array of Days called calendar, which has 31 days
		bool reserved;
		string reservation; 
		Venue * next;						//Pointer to next Venue
	public:
		Venue(string N, string l, int c){			//Function to create a new venue object
			name = N;
			number_of_events = 0;
			capacity = c;
			location = l;
			next = NULL;
			for (int i=0;i<32;i++)				//Creates a day object for all the dates 1 to 31
				calendar[i] = new Day();
		}
		
		bool compare_name(string x){
			return (name==x);
		}
		
		void incn(){
			number_of_events++;
		}
		
		void decn(){
			number_of_events--;
		}
		
		int getn(){
			return number_of_events;
		}
		
		Venue* getnext(){
			return next;
		}
		
		void setnext(Venue* x){
			next = x;
		}
		
		Day* getday(int date){
			return calendar[date];
		}
		
		void setday(int date,Day* x){
			calendar[date]=x;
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

class Congregate{
	private:
		string name;
		string type;
		string start_date;
		string end_date;
		//int syear, smonth, sdate;
		//int eyear, emonth, edate;
		Venue* place;
	public:
		Congregate(string Name, string Type, string x, string y){
			name=Name;
			type=Type;
			/*syear = (x[0]-'0')*1000 + (x[1]-'0')*100 + (x[2]-'0')*10 + (x[3]-'0');
			smonth = (x[5]-'0')*10 + (x[6]-'0');
			sdate = (x[8]-'0')*10 + (x[9]-'0');
			eyear = (y[0]-'0')*1000 + (y[1]-'0')*100 + (y[2]-'0')*10 + (y[3]-'0');
			emonth = (y[5]-'0')*10 + (y[6]-'0');
			edate = (y[8]-'0')*10 + (y[9]-'0');*/
			start_date = x;
			end_date = y;
		}
		
		reserve_venue()
};

class Pin{
	private:
		int number_of_events;
		string pincode;
		Event* sport;

class Locality{
	private:
		int number_of_venues;
		string state;
		string city;
		map<string,int> pincode;
		Pin* pins;

class Country{
	private:
		int number_of_venues;
		string name;
		Locality* area;
		Country* next;
}



void deletelist(Event* Head){
	while (Head){
		Event* temp = Head;
		Head = Head->getnext();
		free(temp);
	}
}

int number_of_congregates=0;                					//Number of venues is set to 0 initially                
Congregate* Cup=NULL;

bool typecheck(string x){
	return ((x=="Concert") || (x=="Games") || (x=="Convention") || (x=="Conference"));
}

bool datecheck(string x){
	if (x.size()!=10)
		return false;
	map<char,int> c = {'0':1, '1':1, '2':1, '3':1, '4':1, '5':1, '6':1, '7':1, '8':1, '9':1};
	if (!c[x[0]] || !c[x[1]] || !c[x[2]] || !c[x[3]] || x[4]!='-' || !c[x[5]] || !c[x[6]] || x[7]!='-' || !c[x[8]] || !c[x[9]])
		return false; 
	int year = (x[0]-'0')*1000 + (x[1]-'0')*100 + (x[2]-'0')*10 + (x[3]-'0');
	int month = (x[5]-'0')*10 + (x[6]-'0');
	int date = (x[8]-'0')*10 + (x[9]-'0');
	if (date < 1 || date > 31 || month < 1 || month > 12 || year < 0)
		return false;
	if ((month == 4 || month == 6 || month == 9 || month == 11) && date==31)
		return false;
	if (month == 2){
		if (year%4 && date >=29)
			return false;
		else if (!(year%4) && date >=30)
			return false;
	}
	return true;
}


void addVenue(string Name, string Location, int Capacity){		//Function to add a venue to the venues linked list
	Venue* temp = NULL;
	Venue* head = Stadium;
	while (head){							//Loop to traverse the linked list of venues
		if (head->compare_name(Name)){				//Checks if the venue name matches
			cout << "-1\nDuplicate Venue Name" << endl;
			return;
		}
		temp=head;						//temp is used to store previous pointer of head
		head=head->getnext();					//When head reaches null, temp will be at the end of venues list
	}								//Loop ends when no venue name matches
	Venue* newVenue = new Venue(Name, Location, Capacity);		//Create a new Venue object
	if (temp==NULL)
		Stadium = newVenue;					//Condition to add first venue
	else
		temp->setnext(newVenue);				//New venue is added to the end of the venues linked list
	number_of_venues = number_of_venues + 1;			//Update number of events in the venue
	cout << "0" << endl;						//Print 0 for success
	return;
}

void  deleteVenue(string Name){						//Function to delete a given venue from the venues linked list
        if (Stadium==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;		//If the venues linked list head is NULL, it means no venue is added
                return;
	}
	else if (Stadium->compare_name(Name)){				//If the required venue is the head of the venues linked list
		Venue* temp = Stadium;
		Stadium = Stadium->getnext();				//Make the head of the linked list to point to its next Venue
		for (int i=1;i<32;i++){
			Day* d = temp->getday(i);
			Event* e = d->getsport();
			deletelist(e);
			free(d);
		}
		free(temp);						//Free and delete the required venue pointer
		number_of_venues = number_of_venues - 1;		//Update number of venues after deletion
		cout << "0" << endl;					//Print 0 for succesful deletion
		return;
	}
        else{								//If venues list is not empty, and head is not the required venue
                Venue *l = Stadium->getnext();				//l stored 2nd venue which is next of head pointer
		Venue *m = Stadium;					//m stored head of venues
                while (l!=NULL){					
                        if (l->compare_name(Name)){			//If the required venue is found
                                Venue *temp1 = l;			
                                m->setnext(l->getnext());		//Previous venue's next points to current venue's next
                                l = m->getnext();
                                for (int i=1;i<32;i++){
					Day* d = temp1->getday(i);
					Event* e = d->getsport();
					deletelist(e);
					free(d);
				}				
                                free(temp1);				//Free and delete the required venue
				number_of_venues = number_of_venues - 1;//Update number of venues after deletion
				cout << "0" << endl;			//Print 0 for success and return from function
				return;					
                        }							
                        else{						
                                l=l->getnext();				//If Required venue isnt found
                                m=m->getnext();				//continue traversing the linked list
                        }						
                }							
        }								
	cout << "-1\nVenue Does Not Exist" << endl;			//If required venue was never found, print -1 and error message
	return;								
}

void showVenues(string location){							//Function to show all the venues added so far
	if (number_of_venues == 0){					//If no venue is added
		cout << "0" << endl;					//Print 0 and return from the functoin
		return;
	}
	else{
		cout << number_of_venues << endl;			//Print number of events added
		Venue* head = Stadium;
		while (head){						//Loop to traverse the venues linked list
			cout << head->getname() << " " << head->getloc() << " " << head->getcap() << endl;//Prints name, location and capacity
			head = head->getnext();
		}
		return;
	}
}




void addCongregation(string Name, string Type, string Start_date, string End_date){
	Congregate* temp = NULL;
	Congregate* head = Cup;
	if (!typecheck(type)){
		cout << "-1\nWrong Type of Congregate" << endl; 	
		return;
	}
	if (!datecheck(Start_date) || !datecheck(End_date)){
		cout << "-1\nDate(s) Provided is/are incorrect" << endl;
		return;
	}
	while (head){							//Loop to traverse the linked list of venues
		if (head->compare_name(Name)){				//Checks if the venue name matches
			cout << "-1\nDuplicate Congregate Name" << endl;
			return;						
		}
		temp=head;						//temp is used to store previous pointer of head
		head=head->getnext();					//When head reaches null, temp will be at the end of venues list
	}								//Loop ends when no venue name matches
	Congregate* newCon = new Congregate(Name, Type, Start_date, End_date);	//Create a new Venue object
	if (temp==NULL)
		Cup = newCon;						//Condition to add first venue
	else	
		temp->setnext(newCon);					//New venue is added to the end of the venues linked list
	number_of_congregates = number_of_congregates + 1;			//Update number of events in the venue
	cout << "0" << endl;						//Print 0 for success
	return;
	
}

void deleteCongregation(string Name){
	

int main(){
	return 0;
}
