#include<iostream>
#include<vector>
#include<chrono>
#include<ctime>
using namespace std;


string get_today(){
	//Current date for Domjudge testcases is 2024-09-01 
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
/*
bool compare_dates(string date1, string x , string date2){
	string d1 = date1.substr(6,4) + date1.substr(3,2) + date1.substr(0,2);
	string d2 = date2.substr(6,4) + date2.substr(3,2) + date2.substr(0,2);
	if (x==">")
		return (d1 > d2);
	else if (x==">=")
		return (d1 >= d2);
	else if (x=="<=")
		return (d1 <= d2);
	else if (x=="<")
		return (d1 < d2);
	return false;
}
*/	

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

string date_of_next_day(string x){
	int year = (x[0]-'0')*1000 + (x[1]-'0')*100 + (x[2]-'0')*10 + (x[3]-'0');
	int month = (x[5]-'0')*10 + (x[6]-'0');
	int date = (x[8]-'0')*10 + (x[9]-'0');
	int n = number_of_days(year, month);
	string y, m, d;
	if (date==n){
		if (month==12){
			year++;
			month = 1;
			date = 1;
		}
		else{
			month++;
			date = 1;
		}
	}
	else
		date++;
	if (date<10)
		d = "0" + to_string(date);
	else
		d = to_string(date);
	if (month<10)
		m = "0" + to_string(month);
	else
		m = to_string(month);
	y = to_string(year);
	string ans = y + "-" + m + "-" + d;
	return ans;
}

string date_of_prev_day(string x){
	int year = (x[0]-'0')*1000 + (x[1]-'0')*100 + (x[2]-'0')*10 + (x[3]-'0');
	int month = (x[5]-'0')*10 + (x[6]-'0');
	int date = (x[8]-'0')*10 + (x[9]-'0');
	//int n = number_of_days(year, month);
	string y, m, d;
	if (date==1){
		if (month==1){
			year--;
			month=12;
			date=31;
		}
		else{
			month--;
			date = number_of_days(year,month);
		}
	}
	else
		date--;
	if (date<10)
		d = "0" + to_string(date);
	else
		d = to_string(date);
	if (month<10)
		m = "0" + to_string(month);
	else
		m = to_string(month);
	y = to_string(year);
	string ans = y + "-" + m + "-" + d;
	return ans;
}
			
void split(vector<string> &X, string s, char d, int n){
	int j=0, start=0;
	int size = s.size();
	for (int i=0;i<size;i++){
		if (s[i]==d){
			X[j]=s.substr(start,i-start);
			j++;
			start=i+1;
		}
	}
	X[n-1] = s.substr(start,s.size()-start);
}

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
		int val = x[i]-'0';
		if ((i==4 || i==7) && x[i]!='-'){
			//cout << 1 << endl;
			return false;
		}
		else if (((i!=4 && i!=7) && (val < 0)) || (val > 9)){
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

class Venue;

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
		//vector<int> hours = vector<int>(96);			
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
			next = NULL;
			daylist = NULL;
		}
};

void clearMonths(Month* Head){
	while (Head){
		Month* temp = Head;
		//cout << temp->y << " " << temp->m << endl;
		//cout << "checkfun" << endl;
		Head = Head->next;
		free(temp);
	}
}


class Program_Dates{
	public:
		string prog;
		string type;
		string l;
		string r;
		int syear, smonth, sdate;
		int eyear, emonth, edate;
		int number_of_events;
		Month* months;
		Program_Dates* next;

		Program_Dates(string P, string t, string x, string y){
			prog = P;
			type = t;
			l = x;
			r = y;
			syear = (x[0]-'0')*1000 + (x[1]-'0')*100 + (x[2]-'0')*10 + (x[3]-'0');
			smonth = (x[5]-'0')*10 + (x[6]-'0');
			sdate = (x[8]-'0')*10 + (x[9]-'0');
			eyear = (y[0]-'0')*1000 + (y[1]-'0')*100 + (y[2]-'0')*10 + (y[3]-'0');
			emonth = (y[5]-'0')*10 + (y[6]-'0');
			edate = (y[8]-'0')*10 + (y[9]-'0');
			number_of_events = 0;
			Month* temp1 = NULL;
			next = NULL;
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

class Program{
	private:
		string name;
		string type;
		string start;
		string end;
		Program* next;
		vector<Venue*> places = vector<Venue*>(0);
		int number_of_reservations;
	public:
		Program(string n, string t, string s, string e){
			name=  n;
			type = t;
			start = s;
			end = e;
			next = NULL;
			number_of_reservations = 0;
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
			return start;
		}
		
		string getend(){
			return end;
		}
		
		void setnext(Program* x){
			next = x;
		}
		
		Program* getnext(){
			return next;
		}
		
		bool isreserved(){
			int size = places.size();
			for (int i=0;i<size;i++){
				if (places[i])
					return true;
			}
			return false;
		}
		
		vector<Venue*> getplaces(){
			return places;
		}	
		
		void reserve_venue(Venue* x){
			places.push_back(x);
		}
		
		void unreserve_venue(Venue* x){
			int size = places.size();
			for (int i=0; i<size; i++){
				if (places[i]==x){
					places[i]=NULL;
					return;
				}
			}
		}
};

class Congregate{
	private:
		string name;
		string type;
		string start_date;
		string end_date;
		vector<string> Allowed_Programs;
		//vector<Venue*> places = vector<Venue*>(0);
		Congregate* next;
		Program* program_list;
		int number_of_programs;
	public:
		Congregate(string Name, string Type, string x, string y){
			name=Name;
			type=Type;
			start_date = x;
			end_date = y;
			next = NULL;
			program_list = NULL;
			number_of_programs = 0;
		}
		
		bool isallowed(string x){
			int size = Allowed_Programs.size();
			for (int i=0;i<size;i++){
				if (Allowed_Programs[i]==x)
					return true;
			}
			return false;
		}
		
		void setPrograms(vector<string> &A){
			Allowed_Programs = A;
		}
		
		bool compare_name(string x){
			return (name==x);
		}
		
		void incp(){
			number_of_programs++;
		}
		
		void decp(){
			number_of_programs--;
		}
		
		int getp(){
			return number_of_programs;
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
		
		Program* getproglist(){
			return program_list;
		}
		
		void setproglist(Program* x){
			program_list = x;
		}
		
		bool addProg(string T, string N, string S, string E){
			if (S<start_date || E > end_date)
				return false;
			Program* temp = program_list;
			Program* newprog = NULL;
			if (temp==NULL){
				newprog = new Program(N, T, S, E);
				program_list = newprog;
				incp();
				return true;
			}
			else{
				while (temp->getnext()){
					//cout << "test" << endl;
					if (temp->getname()==N)
						return false;
					temp = temp->getnext();
				}
				newprog = new Program(N, T, S, E);
				temp->setnext(newprog);
				incp();
				return true;
			}
			return false;
		}
		
		bool delProg(string N){
			Program* temp = program_list;
			Program* temp0 = NULL;
			if (temp==NULL)
				return false;
			else if (temp->getname()==N){
				if (temp->isreserved())
					return false;
				program_list = program_list->getnext();
				free(temp);
				decp();
				return true;
			}	
			else{
				while (temp){
					if (temp->getname() == N){
						if (temp->isreserved())
							return false;
						temp0->setnext(temp->getnext());
						free(temp);
						decp();
						return true;
					}
					temp0 = temp;
					temp = temp->getnext();
				}
			}
			return false;
		}		
};

class Conference: public Congregate{
	public:
		Conference(string n, string s, string e): Congregate(n, "Conference", s, e){
			vector<string> P = {"Workshop", "Main Conference", "Banquet"};
			setPrograms(P);
		}
};

class Games: public Congregate{
	public:
		Games(string n, string s, string e): Congregate(n, "Games", s, e){
			vector<string> P = {"Ceremony", "Track and field", "Indoor games", "Water sports"};
			setPrograms(P);
		}
};

class Concert: public Congregate{
	public:
		Concert(string n, string s, string e): Congregate(n, "Concert", s, e){
			vector<string> P = {"Pre-concert", "Main Concert"};
			setPrograms(P);
		}
};

class Convention: public Congregate{
	public:
		Convention(string n, string s, string e): Congregate(n, "Convention", s, e){
			vector<string> P = {"Food Court", "Exhibition"};
			setPrograms(P);
		}
};

class Venue {								//A Venue class in a linked list format
	private:
		string name;						//It stores the name of the Venue
		string type;
		int number_of_events;					//Number of events organised in the venue in the entire month
		int capacity;						//Capacity of the Venue
		string full_location;					//Location of the Venue
		Program_Dates* calendar;
		string locality;
		string city;
		string state;
		string pin;
		string country;
		vector<string> Allowed_Programs;
		vector<string> Allowed_Congregates;
		Venue * next;						//Pointer to next Venue
	public:
		Venue(string N, string l, int c, string t){		//Function to create a new venue object
			type = t;			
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
		
		bool isallowed(string x, string type){
			//cout << type << endl;
			if (type == "Program"){
				int size = Allowed_Programs.size();
				for (int i=0;i<size;i++){
					if (Allowed_Programs[i]==x){
						//cout << Allowed_Programs[i] << endl;
						return true;
					}
				}
			}
			else if (type == "Congregate"){
				int size = Allowed_Congregates.size();
				for (int i=0;i<size;i++){
					if (Allowed_Congregates[i]==x){
						//cout << Allowed_Congregates[i] << endl;
						return true;
					}
				}
			}
			return false;
		}
		
		void setPrograms(vector<string> &A){
			Allowed_Programs = A;
		}
		
		void setCongregates(vector<string> &A){
			Allowed_Congregates = A;
		}
		
		bool issame(string x, string c){
			return (name==x) && (country==c);
		}
		
		bool ismatch(string loc, string t){
			vector<string> X = vector<string>(4);
			split(X, loc, ':', 4);
			if (X[0]!="" && X[0]!=city)
				return false;
			if (X[1]!="" && X[1]!=state)
				return false;
			if (X[2]!="" && X[2]!=pin)
				return false;
			if (X[3]!="" && X[3]!=country)
				return false;
			if (t!="" && t!=type)
				return false;
			return true;
		}
		
		bool isdupe(string N, string L){
			vector<string> X = vector<string>(5);
			split(X, L, ':', 5);
			return ((N==name) && (X[4]==country));
		}
		
		bool reserve(Congregate* x, Program* y){
			string N = x->getname();
			string P = y->getname();
			string t = y->gettype();
			if (!isallowed(x->gettype(), "Congregate") || !isallowed(t, "Program")){
				//cout << "test_error" << endl;
				return false;
			}
			Program_Dates* temp = calendar;
			Program_Dates* temp0=NULL;
			string s1 = y->getstart();
			string e1 = y->getend();
			if (!(temp) || ((temp) && (temp->prog!=P) && (temp->l > e1))){
				Program_Dates* newdate1 = new Program_Dates(P, t, s1, e1);
				newdate1->next = calendar;
				calendar = newdate1;
				y->incr();
				//cout << 0 << endl;
				return true;
			}
			while (temp){
				if (P == temp->prog){
					//cout << "test_Error2" << endl;
					return false;
				}
				string s2 = temp->l;
				string e2 = temp->r;
				if ((s1>=s2 && s1<=e2) || (e1>=s2 && e1<=e2)){
					//cout << "test_Error3" << endl;
					return false;
				}
				else if (e1 < s2){
					Program_Dates* newdate = new Program_Dates(P, t, s1, e1);
					temp0->next =newdate;
					newdate->next = temp;
					y->incr();
					//cout << 0 << endl;
					return true;
				}
				temp0 = temp;
				temp = temp->next;
			}
			Program_Dates* newdate = new Program_Dates(P, t, s1, e1);
			temp0->next = newdate;
			y->incr();
			//cout << 0 << endl;
			return true;
		}
		
		bool free_reserve(Congregate* x, Program* y){
			string N = x->getname();
			string P = y->getname();
			if (!isallowed(x->gettype(), "Congregate") || (!isallowed(y->gettype(), "Program")))
				return false;
			Program_Dates* temp = calendar;
			Program_Dates* temp0=NULL;
			//cout << "check" << endl;
			if (!temp){
				//cout << "check1" << endl;
				//cout << "-1\nError" << endl;
				return false;
			}
			else if (temp->prog == P){
				/*cout << "check2" << endl;
				if (temp->number_of_events>0){
					//cout << "-1\nError" << endl;
					return false;
				}*/
				number_of_events-=temp->number_of_events;
				calendar = calendar->next;
				//cout<< "check3" << endl;
				Month* tbd = temp->months;
				clearDays(tbd->daylist);
				clearMonths(tbd);
				//cout << "check4" << endl;
				y->decr();
				free(temp);
				//cout << 0 << endl;
				return true;
			}
			else{
				
				temp0 = calendar;
				temp = temp->next;
				while (temp){
					if (temp->prog == P){
						/*if (temp->number_of_events>0){
							//cout << "-1\nError" << endl;
							return false;
						}*/
						number_of_events-= temp->number_of_events;
						temp0->next = temp->next;
						Month* tbd = temp->months;
						clearDays(tbd->daylist);
						clearMonths(tbd);
						y->decr();
						free(temp);
						//cout << 0 << endl;
						return true;
					}
					temp0 = temp;
					temp = temp->next;
				}
			}
			//cout << "-1\nError" << endl;
			return false;
		}		
		
		Program_Dates* getCalendar(){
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
		
		string gettype(){
			return type;
		}
		
		int getcap(){
			return capacity;
		}
};

class Outdoor_Stadium: public Venue{
	public:
		Outdoor_Stadium(string n, string l, int c): Venue(n, l, c, "Outdoor Stadium"){
			vector<string> P = {"Track and field", "Ceremony", "Pre-concert", "Main Concert", "Food Court", "Exhibition"};
			vector<string> C = {"Games", "Concert", "Convention"};
			setPrograms(P);
			setCongregates(C);
		}
};

class Convention_Center: public Venue{
	public:
		Convention_Center(string n, string l, int c): Venue(n, l, c, "Convention Center"){
			vector<string> P = {"Workshop", "Main Conference", "Pre-concert", "Main Concert", "Food Court", "Exhibition", "Banquet"};
			vector<string> C = {"Conference", "Concert", "Convention"};
			setPrograms(P);
			setCongregates(C);
		}
};

class Concert_Hall: public Venue{
	public:
		Concert_Hall(string n, string l, int c): Venue(n, l, c, "Concert Hall"){
			vector<string> P = {"Pre-concert", "Main Concert"};
			vector<string> C = {"Concert"};
			setPrograms(P);
			setCongregates(C);
		}
};

class Hotel: public Venue{
	public:
		Hotel(string n, string l, int c): Venue(n, l, c, "Hotel"){
			vector<string> P = {"Workshop", "Main Conference", "Food Court", "Exhibition", "Banquet"};
			vector<string> C = {"Conference", "Convention"};
			setPrograms(P);
			setCongregates(C);
		}
};

class Indoor_Stadium: public Venue{
	public:
		Indoor_Stadium(string n, string l, int c): Venue(n, l, c, "Indoor Stadium"){
			vector<string> P = {"Indoor games"};
			vector<string> C = {"Games"};
			setPrograms(P);
			setCongregates(C);
		}
};
class Swimming_Pool: public Venue{
	public:
		Swimming_Pool(string n, string l, int c): Venue(n, l, c, "Swimming Pool"){
			vector<string> P = {"Water sports"};
			vector<string> C = {"Games"};
			setPrograms(P);
			setCongregates(C);
		}
};

int number_of_congregates=0;                					//Number of venues is set to 0 initially                
Congregate* Cup = NULL;
Venue* Stadium = NULL;

void addVenue(string Name, string Location, string type, int Capacity){		//Function to add a venue to the venues linked list
	Venue* temp = NULL;
	Venue* head = Stadium;
	while (head){							//Loop to traverse the linked list of venues
		if (head->isdupe(Name, Location)){			//Checks if the venue name matches
			cout << "-1\nError" << endl;
			return;
		}
		temp=head;						//temp is used to store previous pointer of head
		head=head->getnext();					//When head reaches null, temp will be at the end of venues list
	}								//Loop ends when no venue name matches
	Venue* newVenue;
	if (type=="Outdoor Stadium")
		newVenue = new Outdoor_Stadium(Name, Location, Capacity);
	else if (type=="Indoor Stadium")
		newVenue = new Indoor_Stadium(Name, Location, Capacity);
	else if (type=="Swimming Pool")
		newVenue = new Swimming_Pool(Name, Location, Capacity);
	else if (type=="Hotel")
		newVenue = new Hotel(Name, Location, Capacity);
	else if (type=="Convention Center")
		newVenue = new Convention_Center(Name, Location, Capacity);
	else if (type=="Concert Hall")
		newVenue = new Concert_Hall(Name, Location, Capacity);
	else{
		cout << "-1\nError" << endl;
		return;
	}
	if (temp==NULL)
		Stadium = newVenue;					//Condition to add first venue
	else
		temp->setnext(newVenue);				//New venue is added to the end of the venues linked list
	//number_of_venues = number_of_venues + 1;			//Update number of events in the venue
	cout << "0" << endl;						//Print 0 for success
	return;
}

void deleteVenue(string Name, string Country){				//Function to delete a given venue from the venues linked list
        if (Stadium==NULL){
		cout << "-1\nError" << endl;				//If the venues linked list head is NULL, it means no venue is added
                return;
	}
	else if (Stadium->issame(Name, Country)){			//If the required venue is the head of the venues linked list
		if (Stadium->getCalendar()){
			cout << "-1\nError" << endl;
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
					cout << "-1\nError" << endl;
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
	cout << "-1\nError" << endl;				//If required venue was never found, print -1 and error message
	return;								
}

void showVenues(string location, string type=""){		//Function to show all the venues added so far
	int c = 0;						//Print number of events added
	Venue* head = Stadium;
	while (head){						//Loop to traverse the venues linked list
		if (head->ismatch(location, type))
			c++;
		head = head->getnext();
	}
	cout << c << endl;
	head = Stadium;
	while (head){
		if (head->ismatch(location, type))
			cout << head->getname() << " " << head->getloc() << " " << head->gettype() << " " << head->getcap() << endl;
		head = head->getnext();
	}		
	return;
}


void addProgram(string congregate, string type, string name, string start, string end){
	Congregate* tempc = Cup;
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	while (tempc){
		if (congregate == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	if (tempc->addProg(type, name, start, end))
		cout << 0 << endl;
	else
		cout << "-1\nError" << endl;
	return;
}

void deleteProgram(string congregate, string prog){
	Congregate* tempc = Cup;
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	while (tempc){
		if (congregate == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	if (tempc->delProg(prog))
		cout << 0 << endl;
	else
		cout << "-1\nError" << endl;
	return;
}

void showPrograms(string congregate){
	Congregate* tempc = Cup;
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	while (tempc){
		if (congregate == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	cout << tempc->getp() << endl;
	Program* p = tempc->getproglist();
	while (p){
		cout << p->gettype() << " " << p->getname() << " " << p->getstart() << " " << p->getend() << endl;
		p = p->getnext();
	}
	return;
}
	
void reserveVenue(string venue_name, string country, string cong, string program){
	Venue* tempv = Stadium;
	Congregate* tempc = Cup;
	if (tempv==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	while (tempv){
		if (tempv->issame(venue_name, country))
			break;
		tempv = tempv->getnext();
	}
	if (tempv==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	while (tempc){
		if (cong == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	Program* p = tempc->getproglist();
	while (p){
		if (p->getname() == program)
			break;
		p = p->getnext();
	}
	if (p==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	if (tempv->reserve(tempc, p)){
		cout << 0 << endl;
		p->reserve_venue(tempv);
	}
	else
		cout << "-1\nError" << endl;
	return;
}

void freeVenue(string venue_name, string country, string cong, string program){
	Venue* tempv = Stadium;
	Congregate* tempc = Cup;
	if (tempv==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	while (tempv){
		if (tempv->issame(venue_name, country))
			break;
		tempv = tempv->getnext();
	}
	if (tempv==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	while (tempc){
		if (cong == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	Program* p = tempc->getproglist();
	while (p){
		if (p->getname() == program)
			break;
		p = p->getnext();
	}
	if (p==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	if (tempv->free_reserve(tempc, p)){
		cout << 0 << endl;
		p->unreserve_venue(tempv);
	}
	else
		cout << "-1\nError" << endl;
	return;
}

void showReserved(string cong){
	Congregate* tempc = Cup;
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	while (tempc){
		if (cong == tempc->getname())
			break;
		tempc = tempc->getnext();
	}
	if (tempc==NULL){
		cout << "-1\nError" << endl;
		return;
	}
	cout << tempc->getp() << endl;
	Program* p = tempc->getproglist();
	while (p){
		cout << p->getname() << " " << p->gettype() << " " << p->getr() << endl;
		vector<Venue*> V = p->getplaces();
		int size = V.size();
		for (int i=0; i<size; i++){
			if (V[i])
				cout << V[i]->getname() << " " << V[i]->getloc() << " " << V[i]->gettype() << " " << V[i]->getcap() << endl;
		}
		p = p->getnext();
	}
	return;
}

void addCongregation(string Name, string Type, string Start_date, string End_date){
	Congregate* temp = NULL;
	Congregate* head = Cup;
	if (!typecheck(Type)){
		cout << "-1\nError" << endl; 	
		return;
	}
	if (!datecheck(Start_date) || !datecheck(End_date)){
		cout << "-1\nError" << endl;
		return;
	}
	while (head){							//Loop to traverse the linked list of venues
		if (head->compare_name(Name)){				//Checks if the venue name matches
			cout << "-1\nError" << endl;
			return;						
		}
		temp=head;						//temp is used to store previous pointer of head
		head=head->getnext();					//When head reaches null, temp will be at the end of venues list
	}								//Loop ends when no venue name matches
	Congregate* newCon;
	if (Type=="Conference")
		newCon = new Conference(Name, Start_date, End_date);
	else if (Type=="Games")
		newCon = new Games(Name, Start_date, End_date);
	else if (Type=="Concert")
		newCon = new Concert(Name, Start_date, End_date);
	else if (Type=="Convention")
		newCon = new Convention(Name, Start_date, End_date);
	else{
		cout << "-1\nError" << endl;
		return;
	}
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
		cout << "-1\nError" << endl;	//If the venues linked list head is NULL, it means no venue is added
                return;
	}
	else if (Cup->compare_name(Name)){				//If the required venue is the head of the venues linked list
		Congregate* temp = Cup;
		Cup = Cup->getnext();
		Program* prog = temp->getproglist();
		while (prog){
			vector<Venue*> p = prog->getplaces();			//Make the head of the linked list to point to its next Venue
			//cout << p.size() << endl;
			int size = p.size();
			for (int i=0; i<size; i++){
				if (p[i])
					p[i]->free_reserve(temp, prog);
			}
			Program* ptemp = prog;
			prog = prog->getnext();
			free(ptemp);
		}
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
                        	//cout << "congregation to be deleted is" << l->getname() << endl;
                                Congregate *temp1 = l;			
                                m->setnext(l->getnext());		//Previous venue's next points to current venue's next
                                l = m->getnext();
                                Program* prog = temp1->getproglist();
                                while (prog){
		                        vector<Venue*> p = prog->getplaces();	//Make the head of the linked list to point to its next Venue
		                        //cout << temp1->getname() << endl;
		                        //cout << p.size() << endl;
		                        int size = p.size();
		                        //cout << "is segmentation fault after this" << endl;
					for (int i=0; i<size; i++){
						if (p[i])
							p[i]->free_reserve(temp1, prog);
					}
					Program* ptemp = prog;
					prog = prog->getnext();	
					free(ptemp);
				}	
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
	cout << "-1\nError" << endl;		//If required venue was never found, print -1 and error message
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

int main(){
	string today = get_today();
	string input, t;									//Input command string, and string t for junk
	char temp =' ';										//temp character to get in between characters
	while (1){
		//cout << "----------------------------------------------------------------------" << endl;
		//cout << "addVenue\ndeleteVenue\nshowVenues" << endl;
		//cout << "addEvent\ndeleteEvent\nshowEvents\nshowCalendar\nend\n\nType Your Choice: ";
		cin >> input;									//Get the input from std::in
		//printf("\n");
		if ("addCongregation" == input){
			string name, type, start, end;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, name, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, type, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, start, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, end, '"');
			if ((start<today) || (end<today)){
				cout << "-1\nError" << endl;
				continue;
			}
			if (end<start){
				cout << "-1\nError" << endl;
				continue;
			}
			//cout << name << type << start << end << endl;
			addCongregation(name, type, start, end);
		}
		
		else if ("deleteCongregation" == input){
			string name;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, name, '"');
			deleteCongregation(name);
		}
		
		else if ("showCongregations" == input)
			showCongregations();
		
		else if ("addProgram" == input){
			string cong, type, name, start, end;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			temp=' ';
			//cout << cong << endl;
			while (temp!='"')
				temp = getchar();
			getline(cin, type, '"');
			temp=' ';
			//cout << type << endl;
			while (temp!='"')
				temp = getchar();
			getline(cin, name, '"');
			temp=' ';
			//cout << name << endl;
			while (temp!='"')
				temp = getchar();
			getline(cin, start, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, end, '"');
			if ((start<today) || (end<today)){
				cout << "-1\nError" << endl;
				continue;
			}
			if (end<start){
				cout << "-1\nError" << endl;
				continue;
			}
			addProgram(cong, type, name, start, end);
		}
		
		else if ("deleteProgram" == input){
			string cong, prog;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, prog, '"');
			deleteProgram(cong, prog);
		}
		
		else if ("showPrograms" == input){
			string cong;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			showPrograms(cong);
		}
			
		else if ("addVenue" == input){							//if input is addvenue
			string name, type, location;
			int capacity;
			temp=' ';
			while (temp!='"')
				temp = getchar();							//takes a double quote
			if (temp!='"'){
				cout << "-1\nError1" << endl;
				getline(cin, t);
				continue;
			}
			getline(cin, name, '"');
			temp=' ';	
			while (temp!='"')
				temp = getchar();
			getline(cin, location, '"');
			temp = ' ';					//get name until a double quote is seen
			while (temp!='"')
				temp = getchar();
			if (temp!='"'){
				cout << "-1\nError2" << endl;
				getline(cin, t);
				continue;
			}
			getline(cin, type, '"');						//get location until a double quote is seen
			temp = getchar();
			cin >> capacity;							//get capacity
			addVenue(name, location, type, capacity);
		}
		else if ("deleteVenue" == input){						//if input is delvenue
			string name, country;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, name, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, country, '"');
			deleteVenue(name, country);
		}
		else if ("showVenues" == input){
			string location, type;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, location, '"');						//if input is showVenues
			temp = getchar();
			if (temp=='\n'){
				showVenues(location);
				continue;
			}
			else{
				while (temp!='"')
					temp = getchar();
				getline(cin, type, '"');
				showVenues(location, type);
			}
		}
		else if ("reserveVenue" == input){
			string venue, country, cong, prog;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, venue, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, country, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, prog, '"');
			reserveVenue(venue, country, cong, prog);
		}
		else if ("freeVenue" == input){
			string venue, country, cong, prog;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, venue, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, country, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, prog, '"');
			//cout << "check" << endl;
			freeVenue(venue, country, cong, prog);
		}
		else if ("showReserved" == input){
			string cong;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			showReserved(cong);
		}
		/*else if ("addEvent" == input){							//if input is addEvent
			string cong, venue, country, date, start, end, event_name;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, venue, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, country, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, date, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, start, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, end, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, event_name, '"');
			if (!timecheck2(start, end)){
				cout << "-1\nError" << endl;
				continue;
			}
			if (!datecheck(date)){
				cout << "-1\nError" << endl;
				continue;
			}
			addEvent(cong, venue, country, date, start, end, event_name);
		}
		else if ("deleteEvent" == input){							//if input is delEvent
			string cong, venue, country, date, start, event_name;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			//cout << "congregation is " << cong << endl;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, venue, '"');
			//cout << "venue is " << venue << endl;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, country, '"');
			//cout << "country is " << country << endl;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, date, '"');
			//cout << "date is " << date << endl;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, start, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, event_name, '"');
			//cout << "time is " << start << endl;
			if (!timecheck1(start)){
				cout << "-1\nError" << endl;
				continue;
			}
			if (!datecheck(date)){
				cout << "-1\nError" << endl;
				continue;
			}
			deleteEvent(cong, venue, country, date, start, event_name);
		}
		else if ("showEvents" == input){						//if input is showEvents
			string venuename, country, date;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, venuename, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, country, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, date, '"');
			if (!datecheck(date)){
				cout << "-1\nError" << endl;
				continue;
			}
			showEvents(venuename, country, date);
		}
		else if ("showCalendar" == input){						//if input is showCalendar
			string cong, venue, country;
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, cong, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, venue, '"');
			temp=' ';
			while (temp!='"')
				temp = getchar();
			getline(cin, country, '"');
			showCalendar(cong, venue, country);
		}*/
		else if ("End" == input)							//if input is End
			break;
		else
			cout << "-1\nError" << endl;					//if input is something else
		//cout << endl;
	}
	return 0;
}






















