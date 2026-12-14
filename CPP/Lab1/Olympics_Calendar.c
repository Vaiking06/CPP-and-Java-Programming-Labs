#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct event {						//An Event structure in a linked list form
	char name[100];					//It stores the name of the Event
	int start;					//Its start time
	int end;					//Its end time
	struct event *next;				//Pointer to next Event
};
typedef struct event Event;

struct day {						//A day structure
        int number_of_events;				//It stores number of events in the day
        int hours[24];					//An array of hours where hours[i] will be 1 if the slot is occupied
	Event *sport;					//A linked list of Events in that day
};
typedef struct day Day;

struct venue {						//A Venue structure in a linked list format
	char name[100];					//It stores the name of the Venue
        int number_of_events;				//Number of events organised in the venue in the entire month
	int capacity;					//Capacity of the Venue
	char location[100];				//Location of the Venue
	Day* calendar[32];				//An array of Days called calendar, which has 31 days 
        struct venue * next;				//Pointer to next Venue
};
typedef struct venue Venue;

int number_of_venues=0;                               	//Number of venues is set to 0 initially
Venue* Stadium=NULL;					//Linked list head for venues is set to null

void addVenue(char Name[], char Location[], int Capacity){		//Function to add a venue to the venues linked list
	Venue* temp = NULL;						
	Venue* head = Stadium;
	while (head){							//Loop to traverse the linked list of venues
		if (strcmp(Name,head->name)==0){			//Checks if the venue name matches
			printf("-1\nDuplicate Venue Name\n");
			return;
		}
		temp=head;						//temp is used to store previous pointer of head
		head=head->next;					//When head reaches null, temp will be at the end of venues list
	}								//Loop ends when no venue name matches
	Venue* newVenue = (Venue*)malloc(sizeof(Venue));		//Dynamically allocate memory for a new venue
        strcpy(newVenue->name, Name);					//Set the name of the venue
        newVenue->number_of_events = 0;					//Number of Events added to the new venue is 0
        newVenue->capacity = Capacity;					//Set the capacity of the venue
        strcpy(newVenue->location, Location);				//Set the location of the venue
        newVenue->next = NULL;						//Next pointer is NULL
	for (int i=0;i<32;i++)
		newVenue->calendar[i] = (Day*)malloc(sizeof(Day));	//Allocate memory for all Days in the calendar
	if (temp==NULL)
		Stadium = newVenue;					//Condition to add first venue
	else
		temp->next = newVenue;					//New venue is added to the end of the venues linked list
	number_of_venues = number_of_venues + 1;			//Update number of events in the venue
	printf("0\n");							//Print 0 for success
	return;								
}

void  deleteVenue(char Name[]){						//Function to delete a given venue from the venues linked list
        if (Stadium==NULL){						
		printf("-1\nVenue Does Not Exist\n");			//If the venues linked list head is NULL, it means no venue is added
                return;							//Hence we return out of the function by printing -1 and error message
	}
	else if (strcmp(Name,Stadium->name)==0){			//If the required venue is the head of the venues linked list
		Venue* temp = Stadium;
		Stadium = Stadium->next;				//Make the head of the linked list to point to its next Vvnue
		free(temp);						//Free and delete the required venue pointer
		number_of_venues = number_of_venues - 1;		//Update number of venues after deletion
		printf("0\n");						//Print 0 for succesful deletion
		return;
	}
        else{								//If venues list is not empty, and head is not the required venue
                Venue *l = Stadium->next;				//l stored 2nd venue which is next of head pointer
		Venue *m = Stadium;					//m stored head of venues
                while (l!=NULL){
                        if (strcmp(Name,l->name)==0){			//If the required venue is found
                                Venue *temp1 = l;
                                m->next = l->next;			//Previous venue's next points to current venue's next
                                l = m->next;
                                free(temp1);				//Free and delete the required venue
				number_of_venues = number_of_venues - 1;//Update number of venues after deletion
				printf("0\n");				//Print 0 for success and return from function
				return;
                        }
                        else{						//If Required venue isnt found
                                l=l->next;				//continue traversing the linked list
                                m=m->next;				
                        }
                }
        }
	printf("-1\nVenue Does Not Exist\n");				//If required venue was never found, print -1 and error message
	return;
}

void showVenues(){							//Function to show all the venues added so far
	if (number_of_venues == 0){					//If no venue is added
		printf("0\n");						//Print 0 and return from the functoin
		return;
	}
	else{								
		printf("%d\n",number_of_venues);			//Print number of events added
		Venue* head = Stadium;					
		while (head){						//Loop to traverse the venues linked list
			printf("%s %s %d\n", head->name, head->location, head->capacity);	//Prints the name, location and capacity
			head = head->next;
		}
		return;
	}
}

int addEvent(char venue_name[], int date, int from, int to, char event_name[]){			//Function to add an Event at a given venue
	Venue* head = Stadium;
	if (head==NULL){									//If venue is not added
		printf("-1\nVenue Not Added\n");						//Print -1 and error message
		return -2;									//Return -2 to terminate function
	}
	else{
		while (head){									//Loop to traverse venues
			if (strcmp(head->name,venue_name)==0){					//If venue na,e matches
				Day* temp = head->calendar[date];				//temp stores the required Day
				Day* temp2 = head->calendar[date+1];				//temp2 stores next Day for splitting at night
				if (to>from){
					for (int i=from;i<to;i++){
						if (temp->hours[i]==1){				//If hours[i]=1, some other event is scheduled
							printf("-1\nSlot Is Already Filled\n");	//Hence, we print -1 and error message
							return -2;				//return -2 to terminate function
						}						
					}							
					temp->number_of_events = temp->number_of_events + 1;	//Update number of events in the day
					head->number_of_events = head->number_of_events + 1;	//Update number of events in the venue
					for (int i=from;i<to;i++)				//For loop traversing required hours
						temp->hours[i]=1;				//Fill the required hours[i] with 1
					Event* new_event = (Event*)malloc(sizeof(Event));	//Allocate memory for a new event
					strcpy(new_event->name, event_name);			//Store event name
					new_event->start = from;				//Store start time and end time
					new_event->end = to;								
					if (temp->sport==NULL || to <= temp->sport->start){	//If there are no events in the day or
						new_event->next = temp->sport;			//the next event starts after this event ends
						temp->sport = new_event;			//Add the event at the beginning
						head->calendar[date]=temp;			
						return 0;					//return 0 and terminate function;
					}
					else{							
						Event *x = temp->sport;				
						while (x->next){				//Traverse the events linked list
							if (to <= x->next->start){		//Traverse to an event that starts after this
								new_event->next = x->next;	
								x->next = new_event;		//insert the new event
								head->calendar[date]=temp;
								return 0;			//return 0 and terminate function;
							}
							x = x->next;
						}
						new_event->next = x->next;			//If no event starts after this event
						x->next = new_event;				//Add this event in the end
						head->calendar[date]=temp;
						return 0;					//return 0 and terminate function
					}
				}
				else if (from==to)						//If from and to are same, event takes no time
					return -2;
				else{								//Condition to split events
					for (int i=from;i<24;i++){				//Check hours[i] from start till 24
						if (temp->hours[i]==1){
							printf("-1\nSlot Is Already Filled\n");
							return -2;
						}
					}
					for (int i=0;i<to;i++){					//Check hours[i] from 0 till end
						if (temp2->hours[i]==1){
							printf("-1\nSlot Is Already Filled\n");
							return -2;
						}
					}
					addEvent(venue_name, date, from, 24, event_name);	//Add event in this day from start to 24
					addEvent(venue_name, date+1, 0, to, event_name);	//Add event in next day from 0 to end
					head->number_of_events = head->number_of_events - 1;	//decrement number of events in venue because
					return 0;						//both function calls update it
				}
			}
			head = head->next;
		}
	}
	printf("-1\nVenue Not Added\n");							//Print -1 and error message for no venue
        return -2;										//return -2 and terminate function
}

void deleteEvent(char venue_name[], int date, int from, char event_name[]){			//Function to delete an event
	Venue* head = Stadium;
	int to;
        if (head==NULL){									//If no venue is added
                printf("-1\nVenue Not Added\n");						//Print -1 and error message
                return;										//return from the function
        }
        else{
                while (head){									//TRaverse the venues linked list
        	        if (strcmp(head->name,venue_name)==0){					//If venue name matches
				Day* venue_day = head->calendar[date];
				Event* temp = venue_day->sport;					//get a pointer to events in the given date
				if (temp==NULL){						//if events pointer is NULL
					printf("-1\nEvent Not Added\n");			//Print -1 and error message
                			return;							//return from the function
				}
				else if (strcmp(temp->name,event_name)==0){			//If event name matches at head itself
					to = temp->end;
					if (temp->start!=from){					//If start hour does not match
						printf("-1\nStart Hour Does Not Match\n");	//Print -1 and error message
                                                return;						//return from the function
					}
					else{
						venue_day->sport = temp->next;			//Set the event pointer to its next
						free(temp);					//Free and delete therequired event
						for (int i=from;i<to;i++)			//Travers hours[i] from start to end
							venue_day->hours[i] = 0;		//Set hours[i] to 0 to free the slot	
						venue_day->number_of_events-=1;			//Update number of events in the day
						head->number_of_events-= 1;			//update number of events in the venue
						if (to == 24){					//If event ends at EOD
							Day* next_day = head->calendar[date+1];	//Get pointer to next day to check if
												//same event is at the start of next day
												//If yes, delete it
							if (next_day->sport!= NULL && strcmp(next_day->sport->name,event_name)==0){
								Event* temp1 = next_day->sport;
								next_day->sport = next_day->sport->next;
								for (int i=0; i < temp1->end; i++)
									next_day->hours[i]=0;
								free(temp1);
								next_day->number_of_events = next_day->number_of_events - 1;
							}
						}
						printf("0\n");					//Print 0 for succesful deletion
                                                return;						//return from the function
					}
				}
				else{
					Event* x = temp;					//x has head of events list
					temp = temp->next;					//temp has next of head o events
					while (temp!=NULL){					//Traverse the events list
						if (strcmp(temp->name,event_name)==0){		//if event name matches
							to = temp->end;
							if (temp->start!=from){			//If start hour does not match
								printf("-1\nStart Hour Does Not Match\n");//Print -1 and error message
								return;				//return from the function
							}
							else{					//For correct match
								x->next = temp->next;		//Update the next pointer of previous event
								free(temp);			//free and delete required event
								for (int i=from;i<to;i++)	//Same process as above is followed
									venue_day->hours[i] = 0;
								venue_day->number_of_events = venue_day->number_of_events - 1;
								head->number_of_events = head->number_of_events - 1;
								if (to == 24){
                                                        		Day* next_day = head->calendar[date+1];
                                                        		if (next_day->sport!=NULL && strcmp(next_day->sport->name,event_name)==0){
                                                                		Event* temp1 = next_day->sport;
                                                                		next_day->sport = next_day->sport->next;
                                                                		for (int i=0; i < temp1->end; i++)
											next_day->hours[i]=0;
                                                                		free(temp1);
                                                                		next_day->number_of_events = next_day->number_of_events - 1;
                                                        		}
                                                		}
                                                		printf("0\n");
                                                		return;
							}
						}
						else{
							x = x->next;
							temp = temp->next;
						}
					}
					printf("-1\nEvent Not Added At Given Venue\n");		//If event was not found, print -1 and error
					return;							//return from the function
				}
			}
			head = head->next;
		}
		printf("-1\nVenue Not Added\n");						//If venue was not found, print -1 and error
		return;										//return from the function
	}
}

void showEvents(char venue_name[], int date){							//Function to show all events on a given day
	Venue* head = Stadium;
        if (head==NULL){									//If no venue is added
                printf("-1\nVenue Not Added\n");						//Print -1 and error message
                return;										//return from function
        }
        else{
                while (head){									//Traverse the venues linked list
			if (strcmp(venue_name, head->name)==0){					//If venue name matches
				Day* venue_day = head->calendar[date];				//Get the day pointer for given date
				//if (venue_day!=NULL){						
				printf("%d\n",venue_day->number_of_events);			//Print number of events in the day
				Event* x = venue_day->sport;					//Get head pointer of events in the day
				while (x){							//traverse the events linked list
					printf("%s %d %d\n", x->name, x->start, x->end);	//print event name, start and end
					x=x->next;
				}
				return;								//return from function
			}
			head = head->next;
		}
		printf("-1\nVenue Not Added\n");						//Print -1 and error message for no venue
                return;										//return from function
	}
}

void showCalendar(char venue_name[]){								//Function to show calendar
	Venue* head = Stadium;
        if (head==NULL){									//If no venue is added
                printf("-1\nVenue Not Added\n");						//Print -1 and error message
                return;										//return from function
        }
        else{
                while (head){									//Traverse the venues linked list
                        if (strcmp(venue_name, head->name)==0){					//If venue name matches
				printf("%d\n",head->number_of_events);				//Print the number of events in the venue
				for (int i=1;i<31;i++){						//for all 30 days
                                	Day* venue_day = head->calendar[i];
                                	//if (venue_day!=NULL){
                                        printf("%d %d\n", i, venue_day->number_of_events);	//Print the date and the number of events
                                        Event* x = venue_day->sport;				//Get a pointer to events linked list
                                        while (x){						//Traverse the events linked list
                                               	printf("%s %d %d\n", x->name, x->start, x->end);//print event name, start and end
                                               	x=x->next;
                                        }				
				}
				return;
                        }
                        head = head->next;
                }
                printf("-1\nVenue Not Added\n");						//Print -1 and error message for no venue
                return;										//return from function
        }
}

int main(){
	char input[100];										//Input command string 
	while (1){											//Infinite loop
		printf("----------------------------------------------------------------------\n");
		//printf("addVenue\ndeleteVenue\nshowVenues\n");
		//printf("addEvent\ndeleteEvent\nshowEvents\nshowCalendar\nend\n\nType Your Choice: ");
		scanf("%s",input);									//Get the input from std::in
		//printf("\n");
		if (strcmp("addVenue", input)==0){							//if input is addvenue
			char name[100], location[100], temp, t[100];
			int capacity;
			scanf(" \"%[^\"]\"", name);							//scan name between 2 double quotes
			/*temp = getchar();
			if (temp!=' '){
				printf("-1\nProvide a string for location and an integer for capacity\n");
				continue;
			}*/
			temp = getchar();
			temp = getchar();								//2 getchars to get a space and "
			if (temp!='"'){
				printf("-1\nEnter String for locaion\n");
				scanf("%[^\n]", t);
				continue;
			}
			scanf("%[^\"]\"", location);							//scan location until a double quote
			/*temp = getchar();
			if (temp!=' '){
				printf("-1\nProvide an integer for capacity\n");
				continue;
			}*/
			scanf("%d", &capacity);								//get capacity
			addVenue(name,location,capacity);						//Call the addVenue function
		}
		else if (strcmp("delVenue", input)==0){							//if input is delvenue
			char name[100];
			scanf(" \"%[^\"]\"",name);							//Get name between 2 double quotes
			deleteVenue(name);
		}
		else if (strcmp("showVenues", input)==0)						//if input is delVenue
			showVenues();									//Call showVenues
		else if (strcmp("addEvent", input)==0){							//if input is addEvent
			char venuename[100], eventname[100];
			int date, from, to;
			scanf(" \"%[^\"]\" %d %d %d \"%[^\"]\"", venuename, &date, &from, &to, eventname); //Get required inputs
			if (date<=0 || date>=31){							//Check if date is within range
				printf("-1\nInvalid Date\n");
				continue;	
			}
			if (from<0 || from>23 || to<0 || to>24 || from==to){				//Check if hours are within range
				printf("-1\nInvalid Hours\n");
				continue;
			}
			int a = addEvent(venuename,date,from,to,eventname);				//Call the addEvent function
			if (a==0)
				printf("0\n");
		}
		else if (strcmp("delEvent",input)==0){							//if input is delEvent
			char venuename[100], eventname[100];
			int date, from;
			scanf(" \"%[^\"]\" %d %d \"%[^\"]\"", venuename, &date, &from, eventname);	//Get required inputs
			if (date<=0 || date>=31){							//Check if date is within range
				printf("-1\nInvalid Date\n");
				continue;	
			}
			if (from<0 || from>23){								//Check if hours are within range
				printf("-1\nInvalid Hour\n");
				continue;
			}
			deleteEvent(venuename, date, from, eventname);					//Call the deleteEvent function
		}
		else if (strcmp("showEvents", input)==0){						//if input is showEvents
			char venuename[100];
			int date;
			scanf(" \"%[^\"]\" %d", venuename, &date);					//Get inputs
			if (date<=0 || date>=31){							//Check if date is within range
				printf("-1\nInvalid Date\n");
				continue;	
			}
			showEvents(venuename, date);							//Call the showEvents function
		}
		else if (strcmp("showCalendar", input)==0){						//If input is showCalendar
			char venuename[100];
			scanf(" \"%[^\"]\"", venuename);						//Get the venue name
			showCalendar(venuename);							//Call the showCalendar function
		}
		else if (strcmp("End", input)==0)							//If input is End
			break;										//Terminate the infinite loop
		else											//For any other input
			printf("Invalid Choice\n");							//print error message
	}
	return 0;
}

//Add Comments
