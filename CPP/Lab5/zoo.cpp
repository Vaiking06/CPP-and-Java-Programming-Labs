#include<iostream>
#include<vector>
#include<fstream>
#include<exception>
using namespace std;

enum diet_type{herbivore, carnivore};			//enum diet_type for allowed types of mammals
enum size_type{small, medium, large};			//enum size_type for allowed feed sizes of reptiles	
enum bird_feed_type{grain, insect, fish};		//enum bird_feed_type for allowed feed types of birds
enum aqua_feed_type{fishfood, livefish, plants};	//enum aqua_feed_type for allowed feed types of aquatics

int allowed(char cat, string type){			//checks if a species and a species specific attribute are allowed
	if (cat=='M' && (type=="herbivore" || type=="carnivore"))
		return 1;
	else if (cat=='R' && (type=="small" || type=="medium" || type=="large"))
		return 1;
	else if (cat=='B' && (type=="grain" || type=="insect" || type=="fish"))
		return 1;
	else if (cat=='Q' && (type=="fishfood" || type=="livefish" || type=="plants"))
		return 1;
	else if (cat!='M' && cat!='R' && cat!='B' && cat!='Q')
		return 2;
	else
		return 3;
}
		
class Zoo_species{					//Base class Zoo_species. This is an abstract class
	protected:
		string species_name;			//Species name of the zoo species
		int species_count;			//Number of such species existing 
	public:
		Zoo_species* next;			//Pointer to next Zoo_species
		Zoo_species(string x, int c){		//constructor
			species_name = x;
			species_count = c;
		}
		virtual ~Zoo_species(){}				//virtual destructor
		void Set_name(string name){species_name=name;}		//sets the name of the zoo species
		void Set_count(int count){species_count = count;}	//sets the number of such zoo species
		virtual void Print(){cout << species_name << " " << species_count << endl;}	//prints the details
		virtual bool typematch(string type){return false;}	
		friend void add(char cat, string spec, int count, string type);		//defining friend functions
		friend void delt(char cat, string spec, int count);
};
			
class Mammal: public Zoo_species{
	private:
		enum diet_type Diet_type;				//diet_type is a mammal-specific attribute
	public:
		//Mammal* next;
		Mammal(string x, int c, string type): Zoo_species(x, c){//constructor
			if (type == "herbivore")
				Diet_type = herbivore;
			else
				Diet_type = carnivore;
		}
		
		~Mammal(){}						//destructor
		
		void Set_diet_type(enum diet_type x){Diet_type = x;}	//sets the diet type for the mammal
		
		bool typematch(string type){ 				//checks if the type is allowed for a mammal
			return ((type=="herbivore" && Diet_type==herbivore) || (type=="carnivore" && Diet_type==carnivore));
		}
		
		void Print(){						//prints details of the mammal
			string x;
			if (Diet_type==herbivore)
				x = " herbivore";
			else
				x = " carnivore";
			cout << species_name << " " << species_count << x << endl;
		}
};

class Reptile: public Zoo_species{
	private:
		enum size_type Feed_size;				//reptile-specific attribute
	public:
		//Reptile* next;
		Reptile(string x, int c, string type): Zoo_species(x, c){//constructor
			if (type == "small")
				Feed_size = small;
			else if (type == "medium")
				Feed_size = medium;
			else
				Feed_size = large;
		}
		
		~Reptile(){}						//destructor
		
		void Set_feed_size(enum size_type x){Feed_size = x;}	//sets the feed size of the reptile
		
		bool typematch(string type){				//checks if the type is allowed for a reptile
			return ((type=="small" && Feed_size==small) || (type=="medium" && Feed_size==medium) || (type=="large" && Feed_size==large));
		}
		
		void Print(){						//prints the details of a reptile
			string x;
			if (Feed_size == small)
				x = " small";
			else if (Feed_size == medium)
				x = " medium";
			else
				x = " large";
			cout << species_name << " " << species_count << x << endl;
		}
};

class Bird: public Zoo_species{
	private:
		enum bird_feed_type Bird_feed;				//Bird-specific attribute
	public:
		//Bird* next;
		Bird(string x, int c, string type): Zoo_species(x, c){	//constructor
			if (type == "grain")
				Bird_feed = grain;
			else if (type == "insect")
				Bird_feed = insect;
			else
				Bird_feed = fish;
		}
		
		~Bird(){}						//destructor
		
		void Set_bird_feed(enum bird_feed_type x){Bird_feed = x;}//sets the feed type of the bird
			
		bool typematch(string type){				//checks if the type is allowed for a bird
			return ((type=="grain" && Bird_feed==grain) || (type=="insect" && Bird_feed==insect) || (type=="fish" && Bird_feed==fish));
		}
		
		void Print(){						//prints the details of a bird
			string x;
			if (Bird_feed==grain)
				x = " grain";
			else if (Bird_feed==insect)
				x = " insect";
			else
				x = " fish";
			cout << species_name << " " << species_count << x << endl;
		}
};

class Aquatic: public Zoo_species{
	private:
		enum aqua_feed_type Aqua_feed;				//aquatic-specific type
	public:
		//Aquatic* next;
		Aquatic(string x, int c, string type): Zoo_species(x, c){//constructor
			if (type == "fishfood")
				Aqua_feed = fishfood;
			else if (type == "livefish")
				Aqua_feed = livefish;
			else
				Aqua_feed = plants;
		}
		
		~Aquatic(){}						//destructor
		
		void Set_aqua_feed(enum aqua_feed_type x){Aqua_feed = x;}//sets the aqua feed type
		
		bool typematch(string type){				//checks if the given type is allowed for aquatic animals
			return ((type=="fishfood" && Aqua_feed==fishfood) || (type=="livefish" && Aqua_feed==livefish) || (type=="plants" && Aqua_feed==plants));
		}
		
		void Print(){						//prints the details of an aquatic animal
			string x;
			if (Aqua_feed == fishfood)
				x = " fishfood";
			else if (Aqua_feed == livefish)
				x = " livefish";
			else
				x = " plants";
			cout << species_name << " " << species_count << x << endl;
		}
};

vector<Zoo_species*> Animals = {NULL,NULL,NULL,NULL};			//Vector of Zoo_species*. Animals[0] has mammals, 1 has reptiles and so on
int number_of_species=0;
int number_of_mammals=0;
int number_of_reptiles=0;
int number_of_birds=0;
int number_of_aquatics=0;
						
void add(char cat, string spec, int count, string type){		//function to add a new animal
	if (count <= 0){
		cout << "cannot add 0 or less animals" << endl;
		return;
	}
	Zoo_species* temp0=NULL;
	Zoo_species* temp=NULL;						//stores the Zoo_species* pointer to the required type of animals
	if (cat=='M')
		temp = Animals[0];
	else if (cat=='R')
		temp = Animals[1];
	else if (cat=='B')
		temp = Animals[2];
	else if (cat=='Q')
		temp = Animals[3];
	else{
		cout << "Wrong Category" << endl;
		return;
	}
	while (temp){
		if (temp->species_name == spec){			//of species already exists
			if (!temp->typematch(type)){			//checks if attribute type matches with existing
				cout << "Same species cannot have different species specific attributes" << endl;
			}
			else{
				temp->Set_count(temp->species_count + count);	//increases count
				cout << count << " more " << spec << "s are added" << endl;
			}
			return;
		}
		temp0 = temp;
		temp = temp->next;
	}								//code to create new objects of required type
	if (cat=='M'){
		if (temp0)
			temp0->next = new Mammal(spec, count, type);
		else
			Animals[0] = new Mammal(spec, count, type);
		number_of_mammals++;					//incrementing number of mammals
	}
	else if (cat=='R'){
		if (temp0)
			temp0->next = new Reptile(spec, count, type);
		else
			Animals[1] = new Reptile(spec, count, type);
		number_of_reptiles++;					//incremeenting number of reptiles
	}
	else if (cat=='B'){
		if (temp0)
			temp0->next = new Bird(spec, count, type);
		else
			Animals[2] = new Bird(spec, count, type);
		number_of_birds++;					//incremeenting umber of birds
	}
	else if (cat=='Q'){
		if (temp0)
			temp0->next = new Aquatic(spec, count, type);
		else
			Animals[3] = new Aquatic(spec, count, type);
		number_of_aquatics++;					//incrtementing number of aquatics
	}
	number_of_species++;						//icrementing total number of species
	cout << spec << " has been added" << endl;
	return;
}

void delt(char cat, string spec, int count){				//function to delete a given animal
	if (count <= 0){
		cout << "cannot delete 0 or less animals" << endl;		
		return;
	}
	Zoo_species* temp0=NULL;
	Zoo_species* temp=NULL;						//stores the Zoo_species* pointer to the required type of animals
	if (cat=='M')
		temp = Animals[0];
	else if (cat=='R')
		temp = Animals[1];
	else if (cat=='B')
		temp = Animals[2];
	else if (cat=='Q')
		temp = Animals[3];
	else{
		cout << "Wrong Category" << endl;
		return;
	}
	while (temp){
		if (temp->species_name == spec){			//required species is found
			if (count > temp->species_count)		//count of species is less than what is to be deleted
				cout << "There are only " << temp->species_count << " " << spec << "s existing" << endl;
			else if (count == temp->species_count){		//if count is equal, delete the object
				if (temp0){
					temp0->next = temp->next;
					free(temp);
				}
				else{
					if (cat=='M')
						Animals[0] = temp->next;
					else if (cat=='R')
						Animals[1] = temp->next;
					else if (cat=='B')
						Animals[2] = temp->next;
					else if (cat=='Q')
						Animals[3] = temp->next;
					delete(temp);
				}
				if (cat=='M')
					number_of_mammals--;		//decrement number of mammals
				else if (cat=='R')
					number_of_reptiles--;		//decrement number of reptiles
				else if (cat=='B')
					number_of_birds--;		//decrement number of birds
				else if (cat=='Q')
					number_of_aquatics--;		//decrement number of aquatics
				number_of_species--;			//decrement total number of spcies
				cout << "all " << spec << "s have been removed completely" << endl;
			}
			else{
				temp->Set_count(temp->species_count - count);	//just reduce the count by the required amount
				cout << count << " " << spec << "s were deleted" << endl;
			}
			return;
		}
		temp0 = temp;
		temp = temp->next;
	}
	cout << spec << " was not found in the species" << endl;	//when required psecies was not found
	return;
}

void show(char cat){							//function to show animals by category
	Zoo_species* temp=NULL;
	if (cat=='M'){							
		temp = Animals[0];					//gte pointer ot mammals
		cout << "mammal " << number_of_mammals << endl;
	}
	else if (cat=='R'){
		temp = Animals[1];					//get pointer to reptiles
		cout << "reptile " << number_of_reptiles << endl;
	}
	else if (cat=='B'){
		temp = Animals[2];					//get pointer to birds
		cout << "bird " << number_of_birds << endl;
	}
	else if (cat=='Q'){
		temp = Animals[3];					//get pointer to aquatics
		cout << "aquatic " << number_of_aquatics << endl;
	}
	else if (cat=='A'){						//to show all categories
		cout << "total species " << number_of_species << endl;
		show('M');						//recursive call to show mammals
		show('R');						//recursive call to show reptiles
		show('B');						//recursive call to show birds
		show('Q');						//recursive call to show aquatics
	}
	else{
		cout << "Wrong Category" << endl;
		return;
	}
	while (temp){							//prints all animals of same type
		temp->Print();
		temp = temp->next;
	}
}

int main(){
	bool flag = true;
	try{								//if database does not exist
        	ifstream infile("db.txt");
        	if (!infile)
            		throw runtime_error( "+---------------------------------------------------------------+\n|                   \e[1mdatabase does not exist\e[0m                     |\n+---------------------------------------------------------------+\n");
        }
    	catch (runtime_error &rte) {
        	cout << rte.what();
        	flag = false;
        	ofstream outfile("db.txt");				//create the database text file
            	if (!outfile){
            		cout << endl;
	        	cout << "+---------------------------------------------------------------+" << endl;
        		cout << "|                  \e[1mdb.txt has not been created\e[0m                  |" << endl;
        		cout << "+---------------------------------------------------------------+" << endl;
		}
            	else{
            		cout << endl;
        		cout << "+---------------------------------------------------------------+" << endl;
        		cout << "|                   \e[1mdb.txt has been created\e[0m                     |" << endl;
	        	cout << "+---------------------------------------------------------------+" << endl;
		}
            	outfile.close();
    	}
    	if (flag){							//if database already exists
		cout << endl;
    		cout << "+---------------------------------------------------------------+" << endl;
                cout << "|                \e[1mLoading the databse from db.txt\e[0m                |" << endl;
                cout << "+---------------------------------------------------------------+" << endl;
    		cout << endl;
		ifstream infile("db.txt");
    		string line, name, type;
    		int count;
    		getline(infile, line);
    		//number_of_species = stoi(line.substr(14, line.size()-14));
    		getline(infile, line);
    		int temp = stoi(line.substr(7, line.size()-7));
    		for (int i=0;i<temp;i++){
    			getline(infile, name, ' ');
    			getline(infile, line, ' ');
    			getline(infile, type);
    			count = stoi(line);
    			add('M', name, count, type);
    		}
    		getline(infile, line);
    		temp = stoi(line.substr(8, line.size()-8));
    		for (int i=0;i<temp;i++){
    			getline(infile, name, ' ');
    			getline(infile, line, ' ');
    			getline(infile, type);
    			count = stoi(line);
    			add('R', name, count, type);
    		}
    		getline(infile, line);
    		temp = stoi(line.substr(5, line.size()-5));
    		for (int i=0;i<temp;i++){
    			getline(infile, name, ' ');
    			getline(infile, line, ' ');
    			getline(infile, type);
    			count = stoi(line);
    			add('B', name, count, type);
    		}
    		getline(infile, line);
    		temp = stoi(line.substr(8, line.size()-8));
    		for (int i=0;i<temp;i++){
    			getline(infile, name, ' ');
    			getline(infile, line, ' ');
    			getline(infile, type);
    			count = stoi(line);
    			add('Q', name, count, type);
    		}
    		infile.close();							//finish reading from database
		cout << endl;
        	cout << "+---------------------------------------------------------------+" << endl;
        	cout << "|                   \e[1mDatabase has been loaded\e[0m                    |" << endl;
        	cout << "+---------------------------------------------------------------+" << endl;

    	}
    	cout << endl;
	cout << "+---------------------------------------------------------------+" << endl;
	cout << "|                \e[1mYou can enter your commands now\e[0m                |" << endl; 
	cout << "+---------------------------------------------------------------+" << endl;
	cout << endl;
	string cmd="";
	while (1){
		cin >> cmd;
		if (cmd == "add"){						//if command is add
			string cat, name, type, count;
			cin >> cat >> name >> count >> type;
			int c;							//type of category must be a single character
			if (cat.size()!=1){
				cout << "Enter just 1 character for category" << endl;
				cout << "-----------------------------------------------------------------" << endl;
				continue;
			}
			bool flag=true;
			for (int i=0;i<count.size();i++){			//count must be an integer
				if (count[i]-'0'<0 || count[i]-'0'>9)
					flag = false;
			}
			if (!flag){
				cout << "You did not enter an integer for count" << endl;
				cout << "-----------------------------------------------------------------" << endl;
				continue;
			}
			c = stoi(count);
			int ans = allowed(cat[0],type);				//checks if the given category exists, and it's type is allowed
			string x;
			if (cat=="M")
				x = "mammal";
			else if (cat=="R")
				x = "reptile";
			else if (cat=="B")
				x = "bird";
			else
				x = "aquatic";
			if (ans==2){
				cout << "Species type must be M/R/B/Q and not " << cat << endl;
				cout << "-----------------------------------------------------------------" << endl;
				continue;
			}
			else if (ans==3){
				cout << x << " species does not support " << type << " attribute" << endl;
				cout << "-----------------------------------------------------------------" << endl;
				continue;
			}
			else
				add(cat[0], name, c, type);			//calls the add function
		}
		else if (cmd == "delete"){					//if command is delete
			string cat, name, count;
			cin >> cat >> name >> count;
			int c;
			if (cat.size()!=1){					//type of category must be a single character
				cout << "Enter just 1 character for category" << endl;
				cout << "-----------------------------------------------------------------" << endl;
				continue;
			}
			bool flag=true;
			for (int i=0;i<count.size();i++){			//count must be an integer
				if (count[i]-'0'<0 || count[i]-'0'>9)
					flag = false;
			}
			if (!flag){
				cout << "You did not enter an integer for count" << endl;
				cout << "-----------------------------------------------------------------" << endl;
				continue;
			}
			c = stoi(count);
			delt(cat[0], name, c);					//calls the delt function
		}
		else if (cmd == "show"){					//if command is show
			string cat;
			cin >> cat;
			if (cat.size()!=1){					//type of category must be a single character
				cout << "Enter just 1 character for category" << endl;
				cout << "-----------------------------------------------------------------" << endl;
				continue;
			}
			show(cat[0]);						//calls the dhow function
		}
		else if (cmd == "exit"){					//if command is exit
			cout << 0 << endl;
			ofstream outfile("db.txt");				//open db.txt as output file
			streambuf *coutbuf = cout.rdbuf();
    			cout.rdbuf(outfile.rdbuf());
    			show('A');						//output of show(A) command is written to db.txt
    			cout.rdbuf(coutbuf);
    			outfile.close();
    			cout << endl;
                	cout << "+---------------------------------------------------------------+" << endl;
                	cout << "|              \e[1mDatabase has been updated in db.txt\e[0m              |" << endl;
                	cout << "+---------------------------------------------------------------+" << endl;

			break;
		}
		else{								//if none of the specified commands are entered
			string x;
			cout << "invalid command" << endl;
			cout << "-----------------------------------------------------------------" << endl;
			char temp = getchar();
			if (temp=='\n')
				continue;
			else{
				getline(cin, x);
				continue;
			}
		}
		cout << "-----------------------------------------------------------------" << endl;
	}
	return 0;
}

