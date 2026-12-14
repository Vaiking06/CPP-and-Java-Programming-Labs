#include<iostream>
#include<vector>
#include<chrono>
#include<ctime>
using namespace std;

string get_today(){
	auto s = chrono::system_clock::now();
	time_t mytime = chrono::system_clock::to_time_t(s);
	//cout << ctime(&mytime) << endl;
	string x = ctime(&mytime);
	string month = x.substr(4,3);
	string date = x.substr(8,2);
	if (date[0]==' '){
		string temp = date.substr(1,1);
		date = "0" + temp;
	}
	string hours = x.substr(11,2);
	string mins = x.substr(14,2);
	string year = x.substr(20,4);
	string m;
	if (month=="Jan")
		m="01";
	else if (month=="Feb")
		m="02";
	else if (month=="Mar")
		m="03";
	else if (month=="Apr")
		m="04";
	else if (month=="May")
		m="05";
	else if (month=="Jun")
		m="06";
	else if (month=="Jul")
		m="07";
	else if (month=="Aug")
		m="08";
	else if (month=="Sep")
		m="09";
	else if (month=="Oct")
		m="10";
	else if (month=="Nov")
		m="11";
	else if (month=="Dec")
		m="12";
	string D = year + "-" + m + "-" + date;
	return D;
}

int number_of_days(int year, int month){
	if ((month==4) || (month==6) || (month==9) || (month==11))
		return 30;
	else if (month==2){
		if (year%4)
			return 28;
		else
			return 29;
	}
	else
		return 31; 
}

void split(vector<string> &X, string s, char d, int n){
	int j=0, start=0, end=0;
	for (int i=0;i<s.size();i++){
		if (s[i]==d){
			X[j]=s.substr(start,i-start);
			j++;
			start=i+1;
		}
	}
	X[n-1] = s.substr(start,s.size()-start);
}


class Event {								//An Event class in a linked list form
	private:					
		string name;						//It stores the name of the Event
		string start;						//Its start time
		string end;						//Its end time
		Event *next;						//Pointer to next Event
	public:
		Event(string Name, string Start, string End){			//Function to create a new event object
			name = Name;
			start = Start;
			end = End;
			next = NULL;
		}
		
		bool compare_name(string x){
			return (name==x);
		}
		
		string getstart(){
			return start;
		}
		
		string getend(){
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

void clearEvents(Event* Head){
	//cout << "checkfun3" << endl;
	while (Head){
		Event* temp = Head;
		Head = Head->getnext();
		//cout << "checkfun3" << endl;
		free(temp);
	}
}

class Day {								//A day class
	private:
		int date,month,year;
		int number_of_events;					//It stores number of events in the day
		//vector<int> hours = vector<int>(24);			
		int hours[96];
		Day* next;						//An array of hours where hours[i] will be 1 if the slot is occupied
		Day* prev;
		Event *sport;						//A linked list of Events in that day
	public:
		Day(int y, int m, int d){				//Function to create a new day object
			number_of_events = 0;
			sport = NULL;
			next = NULL;
			prev = NULL;
			date = d;
			month = m;
			year = y;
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
		
		Day* getnext(){
			return next;
		}
		
		void setnext(Day* x){
			next = x;
		}
		
		Day* getprev(){
			return prev;
		}
		
		void setprev(Day* x){
			prev = x;
		}
		
		Event* getsport(){
			return sport;
		}
		
		void setsport(Event* x){
			sport = x;
		}
		
		int getdate(){
			return date;
		}
		
		int getmonth(){
			return month;
		}
		
		int getyear(){
			return year;
		}
};

void clearDays(Day* Head){
	while (Head){
		Day* temp = Head;
		//cout << "checkfun2" << endl;
		clearEvents(Head->getsport());
		Head = Head->getnext();
		free(temp);
	}
}

class Month{
	public:
		int y, m;
		Month* next;
		Day* daylist;
		
		Month(int year, int month){
			y = year;
			m = month;
		}
};

void clearMonths(Month* Head){
	while (Head){
		Month* temp = Head;
		//cout << "checkfun" << endl;
		clearDays(temp->daylist);
		Head = Head->next;
		free(temp);
	}
}


class Congregate_Dates{
	public:
		string cong;
		string l;
		string r;
		int syear, smonth, sdate;
		int eyear, emonth, edate;
		int number_of_events;
		Month* months;
		Congregate_Dates* next;

		Congregate_Dates(string C, string x, string y){
			cong = C;
			l = x;
			r = y;
			syear = (x[0]-'0')*1000 + (x[1]-'0')*100 + (x[2]-'0')*10 + (x[3]-'0');
			smonth = (x[5]-'0')*10 + (x[6]-'0');
			sdate = (x[8]-'0')*10 + (x[9]-'0');
			eyear = (y[0]-'0')*1000 + (y[1]-'0')*100 + (y[2]-'0')*10 + (y[3]-'0');
			emonth = (y[5]-'0')*10 + (y[6]-'0');
			edate = (y[8]-'0')*10 + (y[9]-'0');
			number_of_events = 0;
			next = NULL;
			Month* temp1 = NULL;
			Day* tempday1 = NULL;
			Day* tempday2 = NULL;
			for (int i=syear;i<=eyear;i++){
				int j = smonth, k = emonth;
				if (i==syear && i<eyear)
					k = 12;
				else if (i>syear && i<eyear){
					j=1;
					k=12;
				}
				else if (i>syear && i==eyear)
					j = 1;
				while (j<=k){
					Month* temp2 = new Month(i, j);
					int n,lval;
					if (i==syear && j==smonth)
						lval = sdate;
					else
						lval = 1;
					if (i==eyear && j==emonth)
						n = edate;
					else
						n = number_of_days(i,j);
					for (int z=lval;z<=n;z++){
						tempday2 = new Day(i, j, z);
						if (tempday1){
							tempday1->setnext(tempday2);
							tempday2->setprev(tempday1);
							tempday1 = tempday1->getnext();
							if (z==1)
								temp2->daylist = tempday1;
						}
						else{
							tempday2->setprev(tempday1);
							tempday1 = tempday2;
							temp2->daylist = tempday1;
						}
					}
					if (temp1){
						temp1->next = temp2;
						temp1 = temp2;
					}
					else{
						temp1 = temp2;
						months = temp1;
					}
					j++;
				}
			}				
		}
};

class Venue;

class Congregate{
	private:
		string name;
		string type;
		string start_date;
		string end_date;
		vector<Venue*> places;
		Congregate* next;
		int number_of_reservations;
	public:
		Congregate(string Name, string Type, string x, string y){
			name=Name;
			type=Type;
			start_date = x;
			end_date = y;
			next = NULL;
			number_of_reservations = 0;
		}
				
		bool compare_name(string x){
			return (name==x);
		}
		
		vector<Venue*> getplaces(){
			return places;
		}	
		
		void reserve_venue(Venue* x){
			places.push_back(x);
		}
		
		void unreserve_venue(Venue* x){
			for (int i=0; i<places.size(); i++){
				if (places[i]==x)
					places[i]=NULL;
			}
		}
		
		void incr(){
			number_of_reservations++;
		}
		
		void decr(){
			number_of_reservations--;
		}
		
		int getr(){
			return number_of_reservations;
		}
		
		string getname(){
			return name;
		}
		
		string gettype(){
			return type;
		}
		
		string getstart(){
			return start_date;
		}
		
		string getend(){
			return end_date;
		}
		
		Congregate* getnext(){
			return next;
		}
		
		void setnext(Congregate* x){
			next = x;
		}
};

class Venue {								//A Venue class in a linked list format
	private:
		string name;						//It stores the name of the Venue
		int number_of_events;					//Number of events organised in the venue in the entire month
		int capacity;						//Capacity of the Venue
		string full_location;					//Location of the Venue
		//vector<Day*> calendar = vector<Day*>(32);		
		//Month* calendar;					//An array of Days called calendar, which has 31 days
		//bool reserved;
		//TreeNode* res_dates;
		//map<map<map<int,Day*>,int>,int> calendar;
		
		Congregate_Dates* calendar;
		string locality;
		string city;
		string state;
		string pin;
		string country;
		Venue * next;						//Pointer to next Venue
	public:
		Venue(string N, string l, int c){			//Function to create a new venue object
			name = N;
			number_of_events = 0;
			capacity = c;
			full_location = l;
			vector<string> X = vector<string>(5);
			split(X, l, ':', 5);
			locality = X[0];
			city = X[1];
			state = X[2];
			pin = X[3];
			country = X[4];
			calendar = NULL;
			next = NULL;					//Creates a day object for all the dates
		}
		
		//create_days(string s, string e);
		//free_days();
		
		bool issame(string x, string c){
			return (name==x) && (country==c);
		}
		
		bool ismatch(string loc){
			vector<string> X = vector<string>(4);
			split(X, loc, ':', 4);
			if (X[0].size()!=0 && X[0]!=city)
				return false;
			if (X[1].size()!=0 && X[1]!=state)
				return false;
			if (X[2].size()!=0 && X[2]!=pin)
				return false;
			if (X[3].size()!=0 && X[3]!=country)
				return false;
			return true;
		}
		
		bool isdupe(string N, string L){
			vector<string> X = vector<string>(5);
			split(X, L, ':', 5);
			return ((N==name) && (X[4]==country));
		}
		
		bool reserve(Congregate* x){
			Congregate_Dates* temp = calendar;
			Congregate_Dates* temp0=NULL;
			string s1 = x->getstart();
			string e1 = x->getend();
			if (!(temp) || ((temp) && (temp->cong!=x->getname()) && (temp->l>e1))){
				Congregate_Dates* newdate1 = new Congregate_Dates(x->getname(), s1, e1);
				newdate1->next = calendar;
				calendar = newdate1;
				x->incr();
				return true;
			}
			while (temp){
				if (x->getname() == temp->cong)
					return false;
				string s2 = temp->l;
				string e2 = temp->r;
				if (((s1>=s2) && (s1<=e2)) || ((e1>=s2) && (e1<=e2)))
					return false;
				else if (e1 < s2){
					Congregate_Dates* newdate = new Congregate_Dates(x->getname(), s1, e1);
					temp0->next =newdate;
					newdate->next = temp;
					x->incr();
					return true;
				}
				temp0 = temp;
				temp = temp->next;
			}
			Congregate_Dates* newdate = new Congregate_Dates(x->getname(), s1, e1);
			temp0->next = newdate;
			x->incr();
			return true;
		}
		
		bool free_reserve(Congregate* x){
			Congregate_Dates* temp = calendar;
			Congregate_Dates* temp0=NULL;
			//cout << "check" << endl;
			if (!temp){
				//cout << "check1" << endl;
				return false;
			}
			else if (temp->cong == x->getname()){
				//cout << "check2" << endl;
				if (temp->number_of_events>0)
					return false;
				calendar = calendar->next;
				//cout<< "check3" << endl;
				clearMonths(temp->months);
				//cout << "check4" << endl;
				free(temp);
				x->decr();
				return true;
			}
			else{
				
				temp0 = calendar;
				temp = temp->next;
				while (temp){
					if (temp->cong == x->getname()){
						if (temp->number_of_events>0)
							return false;
						temp0->next = temp->next;
						clearMonths(temp->months);
						free(temp);
						x->decr();
						return true;
					}
					temp0 = temp;
					temp = temp->next;
				}
			}
			return false;
		}		
		
		Congregate_Dates* getCalendar(){
			return calendar;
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
		
		string getname(){
			return name;
		}
		
		string getloc(){
			return full_location;
		}
		
		int getcap(){
			return capacity;
		}
};	

int number_of_congregates=0;                					//Number of venues is set to 0 initially                
Congregate* Cup = NULL;
Venue* Stadium = NULL;

bool typecheck(string x){
	return ((x=="Concert") || (x=="Games") || (x=="Convention") || (x=="Conference"));
}

bool timecheck1(string t){
	int h = (t[0]-'0')*10 + (t[1]-'0');
	int m = (t[3]-'0')*10 + (t[4]-'0');
	if (h<0 || h>24 || m<0 || m>45){
		//cout << "c1" << endl;
		return false;
	}
	if (m%15!=0){
		//cout << t[0] << t[1] << t[2] << t[3] << t[4] << endl;
		return false;
	}
	return true;
}

bool timecheck2(string start, string end){
	if (end < start)
		return false;
	int h1 = (start[0]-'0')*10 + (start[1]-'0');
	int h2 = (end[0]-'0')*10 + (end[1]-'0');
	int m1 = (start[3]-'0')*10 + (start[4]-'0');
	int m2 = (end[3]-'0')*10 + (end[4]-'0');
	if (h1<0 || h2<0 || h1>24 || h2>24 || m1<0 || m2<0 || m1>45 || m2>45)
		return false;
	if ((m1 + m2)%15 != 0)
		return false;
	if ((h2*60 + m2)-(h1*60+m1)<30)
		return false;
	return true;
}

bool datecheck(string x){
	if (x.size()!=10){
		//cout << 0 << endl;
		return false;
	}
	//map<char,int> c = {'0':1, '1':1, '2':1, '3':1, '4':1, '5':1, '6':1, '7':1, '8':1, '9':1};
	int i=0;
	while (i<10){
		if ((i==4 || i==7) && x[i]!='-'){
			//cout << 1 << endl;
			return false;
		}
		else if ((i!=4 && i!=7) && (x[i] - '0') < 0 || (x[i] - '0') > 9){
			//cout << 2 << endl;
			return false;
		}
		i++;
	}
	//if (!c[x[0]] || !c[x[1]] || !c[x[2]] || !c[x[3]] || x[4]!='-' || !c[x[5]] || !c[x[6]] || x[7]!='-' || !c[x[8]] || !c[x[9]])
	//	return false; 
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
		if (head->isdupe(Name, Location)){			//Checks if the venue name matches
			cout << "-1\nDuplicate Venue Name in Same Country" << endl;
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
	//number_of_venues = number_of_venues + 1;			//Update number of events in the venue
	cout << "0" << endl;						//Print 0 for success
	return;
}

void  deleteVenue(string Name, string Country){				//Function to delete a given venue from the venues linked list
        if (Stadium==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;		//If the venues linked list head is NULL, it means no venue is added
                return;
	}
	else if (Stadium->issame(Name, Country)){			//If the required venue is the head of the venues linked list
		if (Stadium->getCalendar()){
			cout << "-1\nThe Venue is Reserved" << endl;
			return;
		}
		Venue* temp = Stadium;
		Stadium = Stadium->getnext();				//Make the head of the linked list to point to its next Venue
		free(temp);						//Free and delete the required venue pointer
		//number_of_venues = number_of_venues - 1;		//Update number of venues after deletion
		cout << "0" << endl;					//Print 0 for succesful deletion
		return;
	}
        else{								//If venues list is not empty, and head is not the required venue
                Venue *l = Stadium->getnext();				//l stored 2nd venue which is next of head pointer
		Venue *m = Stadium;					//m stored head of venues
                while (l!=NULL){					
                        if (l->issame(Name, Country)){			//If the required venue is found
                        	if (l->getCalendar()){
					cout << "-1\nThe Venue is Reserved" << endl;
					return;
				}
                                Venue *temp1 = l;			
                                m->setnext(l->getnext());		//Previous venue's next points to current venue's next
                                l = m->getnext();			
                                free(temp1);				//Free and delete the required venue
				//number_of_venues = number_of_venues - 1;//Update number of venues after deletion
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

void showVenues(string location){					//Function to show all the venues added so far
	int c = 0;						//Print number of events added
	Venue* head = Stadium;
	while (head){						//Loop to traverse the venues linked list
		if (head->ismatch(location))
			c++;
		head = head->getnext();
	}
	cout << c << endl;
	head = Stadium;
	while (head){
		if (head->ismatch(location))
			cout << head->getname() << " " << head->getloc() << " " << head->getcap() << endl;//Prints required values
		head = head->getnext();
	}		
	return;
}

void addCongregation(string Name, string Type, string Start_date, string End_date){
	Congregate* temp = NULL;
	Congregate* head = Cup;
	if (!typecheck(Type)){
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
	number_of_congregates++;					//Update number of events in the venue
	cout << "0" << endl;						//Print 0 for success
	return;
	
}

void deleteCongregation(string Name){
	if (Cup==NULL){
		cout << "-1\nCongregation Does Not Exist" << endl;	//If the venues linked list head is NULL, it means no venue is added
                return;
	}
	else if (Cup->compare_name(Name)){				//If the required venue is the head of the venues linked list
		Congregate* temp = Cup;
		Cup = Cup->getnext();
		vector<Venue*> p = temp->getplaces();			//Make the head of the linked list to point to its next Venue
		for (int i=0; i<p.size(); i++)
			p[i]->free_reserve(temp);
		free(temp);						//Free and delete the required venue pointer
		number_of_congregates--;				//Update number of venues after deletion
		cout << "0" << endl;					//Print 0 for succesful deletion
		return;
	}
        else{								//If venues list is not empty, and head is not the required venue
                Congregate *l = Cup->getnext();				//l stored 2nd venue which is next of head pointer
		Congregate *m = Cup;					//m stored head of venues
                while (l!=NULL){					
                        if (l->compare_name(Name)){			//If the required venue is found
                                Congregate *temp1 = l;			
                                m->setnext(l->getnext());		//Previous venue's next points to current venue's next
                                l = m->getnext();
                                vector<Venue*> p = temp1->getplaces();	//Make the head of the linked list to point to its next Venue
				for (int i=0; i<p.size(); i++)
					p[i]->free_reserve(temp1);			
                                free(temp1);				//Free and delete the required venue
				number_of_congregates--;		//Update number of venues after deletion
				cout << "0" << endl;			//Print 0 for success and return from function
				return;					
                        }							
                        else{						
                                l=l->getnext();				//If Required venue isnt found
                                m=m->getnext();				//continue traversing the linked list
                        }						
                }							
        }								
	cout << "-1\nCongregation Does Not Exist" << endl;		//If required venue was never found, print -1 and error message
	return;	
}

void showCongregations(){						//Function to show all the venues added so far
	if (number_of_congregates == 0){				//If no venue is added
		cout << "0" << endl;					//Print 0 and return from the functoin
		return;
	}
	else{
		cout << number_of_congregates << endl;			//Print number of events added
		Congregate* head = Cup;
		while (head){						//Loop to traverse the venues linked list
			cout << head->getname() << " " << head->gettype() << " " << head->getstart() << " " << head->getend() << endl;
			head = head->getnext();
		}
		return;
	}
}

void reserveVenue(string venue_name, string country, string cong){
	Venue* tempv = Stadium;
	Congregate* tempc = Cup;
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	if (tempc==NULL){
		cout << "-1\nCongregation Does Not Exist" << endl;
		return;
	}
	while (tempv){
		if (tempv->issame(venue_name, country))
			break;
		tempv = tempv->getnext();
	}
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	while (tempc){
		if (cong == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nCongregation Does Not Exist" << endl;
		return;
	}
	if (tempv->reserve(tempc)){
		cout << 0 << endl;
		tempc->reserve_venue(tempv);
	}
	else
		cout << "-1\nCould Not Reserve the Venue for the Congregation" << endl;
	return;
}

void freeVenue(string venue_name, string country, string cong){
	Venue* tempv = Stadium;
	Congregate* tempc = Cup;
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	if (tempc==NULL){
		cout << "-1\nCongregation Does Not Exist" << endl;
		return;
	}
	while (tempv){
		if (tempv->issame(venue_name, country))
			break;
		tempv = tempv->getnext();
	}
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	while (tempc){
		if (cong == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nCongregation Does Not Exist" << endl;
		return;
	}
	if (tempv->free_reserve(tempc)){
		cout << 0 << endl;
		tempc->unreserve_venue(tempv);
	}
	else
		cout << "-1\nCould Not Free the Venue from the Congregation" << endl;
	return;
}

void showReserved(string cong){
	Congregate* tempc = Cup;
	if (tempc==NULL){
		cout << "-1\nCongregation Does Not Exist" << endl;
		return;
	}
	while (tempc){
		if (cong == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nCongregation Does Not Exist" << endl;
		return;
	}
	int r = tempc->getr();
	cout << r << endl;
	if (r>0){
		vector<Venue*> p = tempc->getplaces();
		for (int i=0; i<p.size(); i++){
			Venue* temp = p[i];
			if (temp)
				cout << temp->getname() << " " << temp->getloc() << " " << temp->getcap() << endl;
		}
	}
	return;
}

void addEvent(string congregation, string venue_name, string country, string date, string fromT, string toT, string eventName){
	Venue* tempv = Stadium;
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	while (tempv){
		if (tempv->issame(venue_name, country))
			break;
		tempv = tempv->getnext();
	}
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	Congregate_Dates* temp = tempv->getCalendar();
	while (temp){
		if (temp->cong == congregation){
			if (date<temp->l || date>temp->r){
				cout << "-1\nDates are out of range" << endl;
				return;
			}	
			int year = (date[0]-'0')*1000 + (date[1]-'0')*100 + (date[2]-'0')*10 + (date[3]-'0');
			int month = (date[5]-'0')*10 + (date[6]-'0');
			int Date = (date[8]-'0')*10 + (date[9]-'0');
			Month* temp_m = temp->months;
			while (temp_m){
				if (temp_m->y==year && temp_m->m==month){
					Day* temp_d1 = temp_m->daylist;
					while (temp_d1){
						if (temp_d1->getdate() == Date){
							Day* temp_d0 = temp_d1->getprev();
							Day* temp_d2 = temp_d1->getnext();
							int from = ((fromT[0]-'0')*10 + (fromT[1]-'0'))*4 + ((fromT[3]-'0')*10+ (fromT[4]-'0'))/15;
							int to = ((toT[0]-'0')*10 + (toT[1]-'0'))*4 + ((toT[3]-'0')*10 + (toT[4]-'0'))/15;
							if (temp_d1->isfilled(from, to)){
								cout << "-1\nSlot is Filled" << endl;
								return;
							}
							if (to>94 || from<2){
								if (temp_d2){
									if (to == 95 && (temp_d1->isfilled(95,96) || temp_d2->isfilled(0,1))){
										cout << "-1\n30 mins not available after event" << endl;
										return;
									}
									else if (to==96 && temp_d2->isfilled(0,2)){
										cout << "-1\n30 mins not available after event" << endl;
										return;
									}
								}
								if (temp_d0){
									if (from==1 && (temp_d1->isfilled(0,1) || temp_d0->isfilled(95,96))){
										cout << "-1\n30 mins not available before event" << endl;
										return;
									}
									else if (from==0 && temp_d0->isfilled(94,96)){
										cout << "-1\n30 mins not available before event" << endl;
										return;
									}
								}	
							}
							else if (temp_d1->isfilled(to,to+2)){ 
								cout << "-1\n30 mins not available after event" << endl;
								return;
							}
							else if (temp_d1->isfilled(from-2,from)){
								cout << "-1\n30 mins not available before event" << endl;
								return;
							}
							tempv->incn();
							temp->number_of_events++;
							temp_d1->incn();
							temp_d1->sethours(from, to, 1);
							Event* new_event = new Event(eventName, fromT, toT);
							if (!temp_d1->getsport() || toT <= temp_d1->getsport()->getstart()){   
								new_event->setnext(temp_d1->getsport());		
								temp_d1->setsport(new_event);
								cout << 0 << endl;
								return;
							}
							else{
								Event *x = temp_d1->getsport();
								while (x->getnext()){				
									if (toT <= x->getnext()->getstart()){	
										new_event->setnext(x->getnext());
										x->setnext(new_event);
										cout << 0 << endl;
										return;
									}
									x = x->getnext();
								}
								new_event->setnext(x->getnext());		
								x->setnext(new_event);
								cout << 0 << endl;
								return;
							}
						}
						temp_d1 = temp_d1->getnext();
					}
				}
				temp_m = temp_m->next;
			}
		}
		temp = temp->next;		
	}
	return;
}

void deleteEvent(string congregation, string venue_name, string country, string date, string fromT, string event_name){
	Venue* tempv = Stadium;
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	while (tempv){
		if (tempv->issame(venue_name, country))
			break;
		tempv = tempv->getnext();
	}
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	Congregate_Dates* temp = tempv->getCalendar();
	while (temp){
		if (temp->cong == congregation){
			if (date<temp->l || date>temp->r){
				cout << "-1\nDate is out of range" << endl;
				return;
			}	
			int year = (date[0]-'0')*1000 + (date[1]-'0')*100 + (date[2]-'0')*10 + (date[3]-'0');
			int month = (date[5]-'0')*10 + (date[6]-'0');
			int Date = (date[8]-'0')*10 + (date[9]-'0');
			Month* temp_m = temp->months;
			while (temp_m){
				if (temp_m->y==year && temp_m->m==month){
					Day* temp_d1 = temp_m->daylist;
					while (temp_d1){
						if (temp_d1->getdate() == Date){
							Event* temp_e = temp_d1->getsport();
							if (temp_e==NULL){
								cout << "-1\nEvent Not Added" << endl;
								return;
							}
							else if (temp_e->compare_name(event_name)){
								if (temp_e->getstart()!=fromT){
									cout << "-1\nStart Hour Does Not Match" << endl;
						                        return;
								}
								else{
									int from = ((fromT[0]-'0')*10 + (fromT[1]-'0'))*4 + ((fromT[3]-'0')*10+ (fromT[4]-'0'))/15;
									string toT = temp_e->getend();
									int to = ((toT[0]-'0')*10 + (toT[1]-'0'))*4 + ((toT[3]-'0')*10 + (toT[4]-'0'))/15;
									temp_d1->setsport(temp_e->getnext());
									free(temp_e);
									temp_d1->sethours(from, to, 0);
									temp_d1->decn();
									temp->number_of_events--;
									tempv->decn();
									cout << "0" << endl;
						                        return;
								}
							}
							else{
								Event* x = temp_e;
								temp_e = temp_e->getnext();	
								while (temp_e!=NULL){
									if (temp_e->compare_name(event_name)){	
										if (temp_e->getstart()!=fromT){	
											cout << "-1\nStart Hour Does Not Match" << endl;
											return;
										}
										else{					//For correct match
											int from = ((fromT[0]-'0')*10 + (fromT[1]-'0'))*4 + ((fromT[3]-'0')*10+ (fromT[4]-'0'))/15;
											string toT = temp_e->getend();
											int to = ((toT[0]-'0')*10 + (toT[1]-'0'))*4 + ((toT[3]-'0')*10 + (toT[4]-'0'))/15;
											x->setnext(temp_e->getnext());	
											free(temp_e);		
											temp_d1->sethours(from, to, 0);
											temp_d1->decn();
											temp->number_of_events--;
											tempv->decn();
						                        		cout << "0" << endl;
						                        		return;
										}
									}
									else{
										x = x->getnext();
										temp_e = temp_e->getnext();
									}
								}
								cout << "-1\nEvent Not Added At Given Venue" << endl;
								return;
							}
						}
						temp_d1 = temp_d1->getnext();
					}
				}
				temp_m = temp_m->next;
			}
		}
		temp = temp->next;
	}
	return;
}

void showEvents(string venue_name, string country, string date){
	Venue* tempv = Stadium;
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	while (tempv){
		if (tempv->issame(venue_name, country))
			break;
		tempv = tempv->getnext();
	}
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	Congregate_Dates* temp = tempv->getCalendar();
	while (temp){
		if (date>=temp->l && date<=temp->r){
			int year = (date[0]-'0')*1000 + (date[1]-'0')*100 + (date[2]-'0')*10 + (date[3]-'0');
			int month = (date[5]-'0')*10 + (date[6]-'0');
			int Date = (date[8]-'0')*10 + (date[9]-'0');
			Month* temp_m = temp->months;
			while (temp_m){
				if (temp_m->y==year && temp_m->m==month){
					Day* temp_d1 = temp_m->daylist;
					while (temp_d1){
						if (temp_d1->getdate() == Date){
							cout << temp_d1->getn() << endl;
							Event* x = temp_d1->getsport();
							while (x){			//Traverse the events linked list
								cout << x->getname() << " " << x->getstart() << " " << x->getend() << endl;
							x=x->getnext();
							}
						return;
						}
						temp_d1 = temp_d1->getnext();
					}
				}
				temp_m = temp_m->next;
			}
		}
		temp = temp->next;
	}
	cout << "-1\nNo Reservation On The Given Date" << endl;
	return;
}

void showCalendar(string congregation, string venue_name, string country){
	Venue* tempv = Stadium;
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	while (tempv){
		if (tempv->issame(venue_name, country))
			break;
		tempv = tempv->getnext();
	}
	if (tempv==NULL){
		cout << "-1\nVenue Does Not Exist" << endl;
		return;
	}
	Congregate_Dates* temp = tempv->getCalendar();
	while (temp){
		if (temp->cong == congregation){
			cout << temp->number_of_events << endl;
			Day* temp_day = temp->months->daylist;
			while (temp_day){
				cout << temp_day->getyear() << "-" << temp_day->getmonth() << "-" << temp_day->getdate() << " " << temp_day->getn() << endl;
				Event* x = temp_day->getsport();
				while (x){			//Traverse the events linked list
					cout << x->getname() << " " << x->getstart() << " " << x->getend() << endl;
					x=x->getnext();
				}
				temp_day = temp_day->getnext();
			}
			return;
		}
		temp = temp->next;
	}
	cout << "-1\nGiven Congregation Not Present in Venue" << endl;
	return;				
}
				
int main(){
	string today = get_today();
	string input, t;									//Input command string, and string t for junk
	char temp;										//temp character to get in between characters
	while (1){
		cout << "----------------------------------------------------------------------" << endl;
		//cout << "addVenue\ndeleteVenue\nshowVenues" << endl;
		//cout << "addEvent\ndeleteEvent\nshowEvents\nshowCalendar\nend\n\nType Your Choice: ";
		cin >> input;									//Get the input from std::in
		//printf("\n");
		if ("addCongregation" == input){
			string name, type, start, end;
			temp = getchar();
			temp = getchar();
			getline(cin, name, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, type, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, start, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, end, '"');
			if (start<today || end<today){
				cout << "-1\nCannot Add Congregation to the past" << endl;
				continue;
			}
			if (end<start){
				cout << "-1\nCongregation Cannot End Before It Starts" << endl;
				continue;
			}
			addCongregation(name, type, start, end);
		}
		
		else if ("deleteCongregation" == input){
			string name;
			temp = getchar();
			temp = getchar();
			getline(cin, name, '"');
			deleteCongregation(name);
		}
		
		else if ("showCongregations" == input)
			showCongregations();
		
		else if ("addVenue" == input){							//if input is addvenue
			string name, location;
			int capacity;
			temp = getchar();							//takes space
			temp = getchar();							//takes a double quote
			if (temp!='"'){
				cout << "-1\n You did not enter valid parameters" << endl;
				getline(cin, t);
				continue;
			}
			getline(cin, name, '"');						//get name until a double quote is seen
			temp = getchar();
			temp = getchar();
			if (temp!='"'){
				cout << "-1\nYou did not enter valid parameters" << endl;
				getline(cin, t);
				continue;
			}
			getline(cin, location, '"');						//get location until a double quote is seen
			temp = getchar();
			cin >> capacity;							//get capacity
			addVenue(name,location,capacity);
		}
		else if ("deleteVenue" == input){						//if input is delvenue
			string name, country;
			temp = getchar();
			temp = getchar();
			getline(cin, name, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, country, '"');
			deleteVenue(name, country);
		}
		else if ("showVenues" == input){
			string location;
			temp = getchar();
			temp = getchar();
			getline(cin, location, '"');							//if input is showVenues
			showVenues(location);
		}
		else if ("reserveVenue" == input){
			string venue, country, cong;
			temp = getchar();
			temp = getchar();
			getline(cin, venue, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, country, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, cong, '"');
			reserveVenue(venue, country, cong);
		}
		else if ("freeVenue" == input){
			string venue, country, cong;
			temp = getchar();
			temp = getchar();
			getline(cin, venue, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, country, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, cong, '"');
			cout << "check" << endl;
			freeVenue(venue, country, cong);
		}
		else if ("showReserved" == input){
			string cong;
			temp = getchar();
			temp = getchar();
			getline(cin, cong, '"');
			showReserved(cong);
		}
		else if ("addEvent" == input){							//if input is addEvent
			string cong, venue, country, date, start, end, event_name;
			temp = getchar();
			temp = getchar();
			getline(cin, cong, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, venue, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, country, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, date, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, start, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, end, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, event_name, '"');
			if (!timecheck2(start, end)){
				cout << "-1\nInvalid Times" << endl;
				continue;
			}
			if (!datecheck(date)){
				cout << "-1\nInvalid Date" << endl;
				continue;
			}
			addEvent(cong, venue, country, date, start, end, event_name);
		}
		else if ("deleteEvent" == input){							//if input is delEvent
			string cong, venue, country, date, start, event_name;
			temp = getchar();
			temp = getchar();
			getline(cin, cong, '"');
			//cout << "congregation is " << cong << endl;
			temp = getchar();
			temp = getchar();
			getline(cin, venue, '"');
			//cout << "venue is " << venue << endl;
			temp = getchar();
			temp = getchar();
			getline(cin, country, '"');
			//cout << "country is " << country << endl;
			temp = getchar();
			temp = getchar();
			getline(cin, date, '"');
			//cout << "date is " << date << endl;
			temp = getchar();
			temp = getchar();
			getline(cin, start, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, event_name, '"');
			//cout << "time is " << start << endl;
			if (!timecheck1(start)){
				cout << "-1\nInvalid Time" << endl;
				continue;
			}
			if (!datecheck(date)){
				cout << "-1\nInvalid Date" << endl;
				continue;
			}
			deleteEvent(cong, venue, country, date, start, event_name);
		}
		else if ("showEvents" == input){						//if input is showEvents
			string venuename, country, date;
			temp = getchar();
			temp = getchar();
			getline(cin, venuename, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, country, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, date, '"');
			if (!datecheck(date)){
				cout << "-1\nInvalid Date" << endl;
				continue;
			}
			showEvents(venuename, country, date);
		}
		else if ("showCalendar" == input){						//if input is showCalendar
			string cong, venue, country;
			temp = getchar();
			temp = getchar();
			getline(cin, cong, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, venue, '"');
			temp = getchar();
			temp = getchar();
			getline(cin, country, '"');
			showCalendar(cong, venue, country);
		}
		else if ("End" == input)							//if input is End
			break;
		else
			cout << "-1\nInvalid Choice" << endl;					//if input is something else
		//cout << endl;
	}
	return 0;
}
