#include <bits/stdc++.h>
using namespace std;

class Event {
	public:
		string name;
		int start;
		int end;
		Event *next;

		Event(string Name, int Start, int End){
			name = Name;
			start = Start;
			end = End;
			next = NULL;
		}
};

class Day {
	public:
		int number_of_events;
		vector<int> hours = vector<int>(24);
		Event *sport;

		Day(){
			number_of_events = 0;
			sport = NULL;
		}
};

class Venue {
	public:
		string name;
		int number_of_events;
		int capacity;
		string location;
		vector<Day*> calendar = vector<Day*>(32);
		Venue * next;

		Venue(string N, string l, int c){
			name = N;
			number_of_events = 0;
			capacity = c;
			location = l;
			next = NULL;
			for (int i=0;i<32;i++)
				calendar[i] = new Day();
		}
};

int number_of_venues=0;                                
Venue* Stadium=NULL;

void addVenue(string Name, string Location, int Capacity){
	Venue* temp = NULL;
	Venue* head = Stadium;
	while (head){
		if (Name==head->name){
			cout << "-1\nError" << endl;
			return;
		}
		temp=head;
		head=head->next;
	}
	Venue* newVenue = new Venue(Name, Location, Capacity);
	if (temp==NULL)
		Stadium = newVenue;
	else
		temp->next = newVenue;
	number_of_venues = number_of_venues + 1;
	cout << "0" << endl;
	return;
}

void  deleteVenue(string Name){
        if (Stadium==NULL){
		cout << "-1\nError" << endl;
                return;
	}
	else if (Stadium->name==Name){
		Venue* temp = Stadium;
		Stadium = Stadium->next;
		free(temp);
		number_of_venues = number_of_venues - 1;
		cout << "0" << endl;
		return;
	}
        else{
                Venue *l = Stadium->next;
		Venue *m = Stadium;
                while (l!=NULL){
                        if (Name==l->name){
                                Venue *temp1 = l;
                                m->next = l->next;
                                l = m->next;
                                free(temp1);
				number_of_venues = number_of_venues - 1;
				cout << "0" << endl;
				return;
                        }
                        else{
                                l=l->next;
                                m=m->next;
                        }
                }
        }
	cout << "-1\nError" << endl;
	return;
}

void showVenues(){
	if (number_of_venues == 0){
		cout << "0" << endl;
		return;
	}
	else{
		cout << number_of_venues << endl;
		Venue* head = Stadium;
		while (head){
			cout << head->name << " " << head->location << " " << head->capacity << endl;
			head = head->next;
		}
		return;
	}
}

int addEvent(string venue_name, int date, int from, int to, string event_name){
	Venue* head = Stadium;
	if (head==NULL){
		cout << "-1\nError" << endl;
		return -2;
	}
	else{
		while (head){
			if (head->name == venue_name){
				Day* temp = head->calendar[date];
				Day* temp2 = head->calendar[date+1];
				if (to>from){
					for (int i=from;i<to;i++){
						if (temp->hours[i]==1){
							cout << "-1\nError" << endl;
							return -2;
						}
					}
					temp->number_of_events = temp->number_of_events + 1;
					head->number_of_events = head->number_of_events + 1;
					for (int i=from;i<to;i++)
						temp->hours[i]=1;
					Event* new_event = new Event(event_name, from, to);
					//Event* venue_event = temp->sport;
					if (temp->sport==NULL || to < temp->sport->start){
						new_event->next = temp->sport;
						temp->sport = new_event;
						head->calendar[date]=temp;
						return 0;
					}
					else{
						Event *x = temp->sport;
						while (x->next){
							if (to < x->next->start){
								new_event->next = x->next;
								x->next = new_event;
								head->calendar[date]=temp;
								return 0;
							}
							x = x->next;
						}
						new_event->next = x->next;
						x->next = new_event;
						head->calendar[date]=temp;
						return 0;
					}
				}
				else if (from==to)
					return -2;
				else{
					for (int i=from;i<24;i++){
						if (temp->hours[i]==1){
							cout << "-1\nError" << endl;
							return -2;
						}
					}
					for (int i=0;i<to;i++){
						if (temp2->hours[i]==1){
							cout << "-1\nError" << endl;
							return -2;
						}
					}
					addEvent(venue_name, date, from, 24, event_name);
					addEvent(venue_name, date+1, 0, to, event_name);
					head->number_of_events = head->number_of_events - 1;
					return 0;	
				}
			}
			head = head->next;
		}
	}
	cout << "-1\nError" << endl;
        return -2;
}

void deleteEvent(string venue_name, int date, int from, string event_name){
	Venue* head = Stadium;
	int to;
        if (head==NULL){
                cout << "-1\nError" << endl;
                return;
        }
        else{
                while (head){
        	        if (head->name == venue_name){
				Day* venue_day = head->calendar[date];
				Event* temp = venue_day->sport;
				if (temp==NULL){
					cout << "-1\nError" << endl;
                			return;
				}
				else if (temp->name == event_name){
					to = temp->end;
					if (temp->start!=from){
						cout << "-1\nError" << endl;
                                                return;
					}
					else{
						venue_day->sport = temp->next;
						free(temp);
						for (int i=from;i<to;i++)
							venue_day->hours[i] = 0;
						venue_day->number_of_events = venue_day->number_of_events - 1;
						head->number_of_events = head->number_of_events - 1;
						if (to == 24){
							Day* next_day = head->calendar[date+1];
							if (next_day->sport!= NULL && next_day->sport->name == event_name){
								Event* temp1 = next_day->sport;
								next_day->sport = next_day->sport->next;
								for (int i=0; i < temp1->end; i++)
									next_day->hours[i]=0;
								free(temp1);
								next_day->number_of_events = next_day->number_of_events - 1;
							}
						}
						cout << "0" << endl;
                                                return;
					}
				}
				else{
					Event* x = temp;
					temp = temp->next;
					while (temp!=NULL){
						if (temp->name == event_name){
							to = temp->end;
							if (temp->start!=from){
								cout << "-1\nError" << endl;
								return;
							}
							else{
								x->next = temp->next;
								free(temp);
								for (int i=from;i<to;i++)
									venue_day->hours[i] = 0;
								venue_day->number_of_events = venue_day->number_of_events - 1;
								head->number_of_events = head->number_of_events - 1;
								if (to == 24){
                                                        		Day* next_day = head->calendar[date+1];
                                                        		if (next_day->sport!= NULL && next_day->sport->name == event_name){
                                                                		Event* temp1 = next_day->sport;
                                                                		next_day->sport = next_day->sport->next;
                                                                		for (int i=0; i < temp1->end; i++)
											next_day->hours[i]=0;
                                                                		free(temp1);
                                                                		next_day->number_of_events = next_day->number_of_events - 1;
                                                        		}
                                                		}
                                                		cout << "0" << endl;
                                                		return;
							}
						}
						else{
							x = x->next;
							temp = temp->next;
						}
					}
					cout << "-1\nError" << endl;
					return;
				}
			}
			head = head->next;
		}
		cout << "-1\nError" << endl;
		return;
	}
}

void showEvents(string venue_name, int date){
	Venue* head = Stadium;
        if (head==NULL){
                cout << "-1\nError" << endl;
                return;
        }
        else{
                while (head){
			if (venue_name == head->name){
				Day* venue_day = head->calendar[date];
				if (venue_day!=NULL){
					cout << venue_day->number_of_events << endl;
					Event* x = venue_day->sport;
					while (x){
						cout << x->name << " " << x->start << " " << x->end << endl;
						x=x->next;
					}
				}
				else
					cout << "0" << endl;
				return;
			}
			head = head->next;
		}
		cout << "-1\nError" << endl;
                return;
	}
}

void showCalendar(string venue_name){
	Venue* head = Stadium;
        if (head==NULL){
                cout << "-1\nError" << endl;
                return;
        }
        else{
                while (head){
                        if (venue_name == head->name){
				cout << head->number_of_events << endl;
				for (int i=1;i<31;i++){
                                	Day* venue_day = head->calendar[i];
                                	if (venue_day!=NULL){
                                        	cout << i << " " << venue_day->number_of_events << endl;
                                        	Event* x = venue_day->sport;
                                        	while (x){
                                                	cout << x->name << " " << x->start << " " << x->end << endl;
                                                	x=x->next;
                                        	}
                                	}
                                	else
                                        	cout << i << " " << 0 << endl;
				}
				return;
                        }
                        head = head->next;
                }
                cout << "-1\nError" << endl;
                return;
        }
}

int main(){
	string input, t;
	char temp;
	while (1){
		//cout << "addVenue\ndeleteVenue\nshowVenues" << endl;
		//cout << "addEvent\ndeleteEvent\nshowEvents\nshowCalendar\nend\n\nType Your Choice: ";
		cin >> input;
		//printf("\n");
		if ("addVenue" == input){
			string name, location;
			int capacity;
			temp = getchar();
			temp = getchar();
			if (temp!='"'){
				cout << "-1\nError" << endl;
				getline(cin, t);
				continue;
			}
			getline(cin, name, '"');
			temp = getchar();
			//cout << temp << endl;
			temp = getchar();
			//cout << temp << endl;
			if (temp!='"'){
				cout << "-1\nError" << endl;
				getline(cin, t);
				continue;
			}
			getline(cin, location, '"');
			temp = getchar();
			cin >> capacity;
			addVenue(name,location,capacity);
		}
		else if ("delVenue" == input){
			string name;
			temp = getchar();
			temp = getchar();
			getline(cin, name, '"');
			deleteVenue(name);
		}
		else if ("showVenues" == input)
			showVenues();
		else if ("addEvent" == input){
			string venuename, eventname;
			int date, from, to;
			temp = getchar();
			temp = getchar();
			getline(cin, venuename, '"');
			temp = getchar();
			cin >> date >> from >> to;
			temp = getchar();
			temp = getchar();
			getline(cin, eventname, '"');
			if (date<=0 || date>=31){
				cout << "-1\nError" << endl;
				continue;	
			}
			if (from<0 || from>23 || to<0 || to>24 || from >= to){
				cout << "-1\nError" << endl;
				continue;
			}
			int a = addEvent(venuename,date,from,to,eventname);
			if (a==0)
				cout << "0" << endl;
		}
		else if ("delEvent" == input){
			string venuename, eventname;
			int date, from;
			temp = getchar();
			temp = getchar();
			getline(cin, venuename, '"');
			cin >> date >> from;
			temp = getchar();
			temp = getchar();
			getline(cin, eventname, '"');
			if (date<=0 || date>=31){
				cout << "-1\nError" << endl;
				continue;	
			}
			if (from<0 || from>23){
				cout << "-1\nError" << endl;
				continue;
			}
			deleteEvent(venuename, date, from, eventname);
		}
		else if ("showEvents" == input){
			string venuename;
			int date;
			temp = getchar();
			temp = getchar();
			getline(cin, venuename, '"');
			cin >> date;
			if (date<=0 || date>=31){
				cout << "-1\nError" << endl;
				continue;	
			}
			showEvents(venuename, date);
		}
		else if ("showCalendar" == input){
			string venuename;
			temp = getchar();
			temp = getchar();
			getline(cin, venuename, '"');
			showCalendar(venuename);
		}
		else if ("End" == input)
			break;
		else
			cout << "-1\nError" << endl;
		//cout << endl;
	}
	return 0;
}

//Add Comments
