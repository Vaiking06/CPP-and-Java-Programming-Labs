#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct event {
	char name[100];
	int start;
	int end;
	struct event *next;
};
typedef struct event Event;

struct day {
        int number_of_events;
        int hours[24];
	Event *sport;
};
typedef struct day Day;

struct venue {
	char name[100];
        int number_of_events;
	int capacity;
	char location[100];
	Day* calendar[32];
        struct venue * next;
};
typedef struct venue Venue;

int number_of_venues=0;                                
Venue* Stadium=NULL;

void addVenue(char Name[], char Location[], int Capacity){
	Venue* temp = NULL;
	Venue* head = Stadium;
	while (head){
		if (strcmp(Name,head->name)==0){
			printf("-1\nError\n");
			return;
		}
		temp=head;
		head=head->next;
	}
	Venue* newVenue = (Venue*)malloc(sizeof(Venue));
        strcpy(newVenue->name, Name);
        newVenue->number_of_events = 0;
        newVenue->capacity = Capacity;
        strcpy(newVenue->location, Location);
        newVenue->next = NULL;
	for (int i=0;i<32;i++)
		newVenue->calendar[i] = (Day*)malloc(sizeof(Day));
	if (temp==NULL)
		Stadium = newVenue;
	else
		temp->next = newVenue;
	number_of_venues = number_of_venues + 1;
	printf("0\n");
	return;
}

void  deleteVenue(char Name[]){
        if (Stadium==NULL){
		printf("-1\nError\n");
                return;
	}
	else if (strcmp(Name,Stadium->name)==0){
		Venue* temp = Stadium;
		Stadium = Stadium->next;
		free(temp);
		number_of_venues = number_of_venues - 1;
		printf("0\n");
		return;
	}
        else{
                Venue *l = Stadium->next;
		Venue *m = Stadium;
                while (l!=NULL){
                        if (strcmp(Name,l->name)==0){
                                Venue *temp1 = l;
                                m->next = l->next;
                                l = m->next;
                                free(temp1);
				number_of_venues = number_of_venues - 1;
				printf("0\n");
				return;
                        }
                        else{
                                l=l->next;
                                m=m->next;
                        }
                }
        }
	printf("-1\nError\n");
	return;
}

void showVenues(){
	if (number_of_venues == 0){
		printf("0\n");
		return;
	}
	else{
		printf("%d\n",number_of_venues);
		Venue* head = Stadium;
		while (head){
			printf("%s %s %d\n", head->name, head->location, head->capacity);
			head = head->next;
		}
		return;
	}
}

int addEvent(char venue_name[], int date, int from, int to, char event_name[]){
	Venue* head = Stadium;
	if (head==NULL){
		printf("-1\nError\n");
		return -2;
	}
	else{
		while (head){
			if (strcmp(head->name,venue_name)==0){
				Day* temp = head->calendar[date];
				Day* temp2 = head->calendar[date+1];
				if (to>from){
					for (int i=from;i<to;i++){
						if (temp->hours[i]==1){
							printf("-1\nError\n");
							return -2;
						}
					}
					temp->number_of_events = temp->number_of_events + 1;
					head->number_of_events = head->number_of_events + 1;
					for (int i=from;i<to;i++)
						temp->hours[i]=1;
					Event* new_event = (Event*)malloc(sizeof(Event));
					strcpy(new_event->name, event_name);
					new_event->start = from;
					new_event->end = to;
					//Event* venue_event = temp->sport;
					if (temp->sport==NULL || to < temp->sport->start){
						new_event->next = temp->sport;
						temp->sport = new_event;
						head->calendar[date]=temp;
						//printf("0\n");
						return 0;
					}
					else{
						Event *x = temp->sport;
						while (x->next){
							if (to < x->next->start){
								new_event->next = x->next;
								x->next = new_event;
								head->calendar[date]=temp;
								//printf("0\n");
								return 0;
							}
							x = x->next;
						}
						new_event->next = x->next;
						x->next = new_event;
						head->calendar[date]=temp;
						//printf("0\n");
						return 0;
					}
				}
				else if (from==to)
					return -2;
				else{
					for (int i=from;i<24;i++){
						if (temp->hours[i]==1){
							printf("-1\nError\n");
							return -2;
						}
					}
					for (int i=0;i<to;i++){
						if (temp2->hours[i]==1){
							printf("-1\nError\n");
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
	printf("-1\nError\n");
        return -2;
}

void deleteEvent(char venue_name[], int date, int from, char event_name[]){
	Venue* head = Stadium;
	int to;
        if (head==NULL){
                printf("-1\nError\n");
                return;
        }
        else{
                while (head){
        	        if (strcmp(head->name,venue_name)==0){
				Day* venue_day = head->calendar[date];
				Event* temp = venue_day->sport;
				if (temp==NULL){
					printf("-1\nError\n");
                			return;
				}
				else if (strcmp(temp->name,event_name)==0){
					to = temp->end;
					if (temp->start!=from){
						printf("-1\nError\n");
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
							if (next_day->sport!= NULL && strcmp(next_day->sport->name,event_name)==0){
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
					Event* x = temp;
					temp = temp->next;
					while (temp!=NULL){
						if (strcmp(temp->name,event_name)==0){
							to = temp->end;
							if (temp->start!=from){
								printf("-1\nError\n");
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
                                                        		if (next_day->sport!= NULL && strcmp(next_day->sport->name,event_name)==0){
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
					printf("-1\nError\n");
					return;
				}
			}
			head = head->next;
		}
		printf("-1\nError\n");
		return;
	}
}

void showEvents(char venue_name[], int date){
	Venue* head = Stadium;
        if (head==NULL){
                printf("-1\nError\n");
                return;
        }
        else{
                while (head){
			if (strcmp(venue_name, head->name)==0){
				Day* venue_day = head->calendar[date];
				if (venue_day!=NULL){
					printf("%d\n",venue_day->number_of_events);
					Event* x = venue_day->sport;
					while (x){
						printf("%s %d %d\n", x->name, x->start, x->end);
						x=x->next;
					}
				}
				else
					printf("0\n");
				return;
			}
			head = head->next;
		}
		printf("-1\nError\n");
                return;
	}
}

void showCalendar(char venue_name[]){
	Venue* head = Stadium;
        if (head==NULL){
                printf("-1\nError\n");
                return;
        }
        else{
                while (head){
                        if (strcmp(venue_name, head->name)==0){
				printf("%d\n",head->number_of_events);
				for (int i=1;i<31;i++){
                                	Day* venue_day = head->calendar[i];
                                	if (venue_day!=NULL){
                                        	printf("%d %d\n", i, venue_day->number_of_events);
                                        	Event* x = venue_day->sport;
                                        	while (x){
                                                	printf("%s %d %d\n", x->name, x->start, x->end);
                                                	x=x->next;
                                        	}
                                	}
                                	else
                                        	printf("%d 0\n", i);
				}
				return;
                        }
                        head = head->next;
                }
                printf("-1\nError\n");
                return;
        }
}

int main(){
	char input[100];
	while (1){
		//printf("addVenue\ndeleteVenue\nshowVenues\n");
		//printf("addEvent\ndeleteEvent\nshowEvents\nshowCalendar\nend\n\nType Your Choice: ");
		scanf("%s",input);
		//printf("\n");
		if (strcmp("addVenue", input)==0){
			char name[100], location[100], temp, t[100];
			int capacity;
			scanf(" \"%[^\"]\"", name);
			/*temp = getchar();
			if (temp!=' '){
				printf("-1\nProvide a string for location and an integer for capacity\n");
				continue;
			}*/
			temp = getchar();
			temp = getchar();
			if (temp!='"'){
				printf("-1\nError\n");
				scanf("%[^\n]", t);
				continue;
			}
			scanf("%[^\"]\"", location);
			/*temp = getchar();
			if (temp!=' '){
				printf("-1\nProvide an integer for capacity\n");
				continue;
			}*/
			scanf("%d", &capacity);
			addVenue(name,location,capacity);
		}
		else if (strcmp("delVenue", input)==0){
			char name[100];
			scanf(" \"%[^\"]\"",name);
			deleteVenue(name);
		}
		else if (strcmp("showVenues", input)==0)
			showVenues();
		else if (strcmp("addEvent", input)==0){
			char venuename[100], eventname[100];
			int date, from, to;
			scanf(" \"%[^\"]\" %d %d %d \"%[^\"]\"", venuename, &date, &from, &to, eventname);
			if (date<=0 || date>=31){
				printf("-1\nError\n");
				continue;	
			}
			if (from<0 || from>23 || to<0 || to>24 || from>=to){
				printf("-1\nError\n");
				continue;
			}
			int a = addEvent(venuename,date,from,to,eventname);
			if (a==0)
				printf("0\n");
		}
		else if (strcmp("delEvent",input)==0){
			char venuename[100], eventname[100];
			int date, from;
			scanf(" \"%[^\"]\" %d %d \"%[^\"]\"", venuename, &date, &from, eventname);
			if (date<=0 || date>=31){
				printf("-1\nError\n");
				continue;	
			}
			if (from<0 || from>23){
				printf("-1\nError\n");
				continue;
			}
			deleteEvent(venuename, date, from, eventname);
		}
		else if (strcmp("showEvents", input)==0){
			char venuename[100];
			int date;
			scanf(" \"%[^\"]\" %d", venuename, &date);
			if (date<=0 || date>=31){
				printf("-1\nError\n");
				continue;	
			}
			showEvents(venuename, date);
		}
		else if (strcmp("showCalendar", input)==0){
			char venuename[100];
			scanf(" \"%[^\"]\"", venuename);
			showCalendar(venuename);
		}
		else if (strcmp("End", input)==0)
			break;
		else
			printf("Invalid Choice\n");
		//printf("\n");
	}
	return 0;
}

//Add Comments
