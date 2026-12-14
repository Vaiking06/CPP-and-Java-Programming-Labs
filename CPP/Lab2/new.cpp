#include<bits/stdc++.h>
//#include<ssteam>
//#include<iomanip>
using namespace std;

class Day{
	public:
		int n;
		int hours[24];

		Day(){
			n=0;
		}
};


class idk {
	private:
		int a,b; 
	public:
		vector <Day*> A = vector<Day*>(32);
		idk(int x, int y){
			a=x;
			b=y;
		}

		int geta(){
			return a;
		}
		int getb(){
			return b;
		}
		void seta(int x){
			a=x;
		}
		void setb(int x){
			b=x;
		}
};

void split(vector<string> &X, string s, char d){
	int j=0, start=0, end=0;
	for (int i=0;i<s.size();i++){
		if (s[i]==d){
			X[j]=s.substr(start,i-start);
			j++;
			start=i+1;
		}
	}
	X[3] = s.substr(start,s.size()-start);
}

int main(){
	/*
	int a = nullptr==NULL;
	cout << a << endl;
	char x;
	string a,b;
	int c;
	x = getchar();
	getline(cin, a, '"');
	cin >> c;
	//cout << a << endl;
	x = getchar();
	x = getchar();
	getline(cin, b, '"');
	cout << a << " " << c << " " <<  b << endl;
	string a;
	cin >> a;
	char temp;
	temp = getchar();
	temp = getchar();
	getline(cin , a, '"');
	cout << temp;*
	idk * obj = new idk(5,6);
	int x = obj->geta();
	cout << x << endl;
	obj->seta(10);
	x = obj->geta();
	cout << x << endl;
	for (int i=0;i<25;i++){
		obj->A[i] = new Day();
	}
	Day* temp = obj->A[5];
	for (int i=0;i<25;i++){
		free(obj->A[i]);
	}
	free(obj);
	cout << temp->n << endl;
	string a,b,c;
	getline(cin, a, '-');
	getline(cin, b, '-');
	getline(cin, c);
	cout << a << " " << b << " " << c << endl;
	int i = a=="2024";
	cout << i << endl;
	string input;
	cin >> input;
	vector<string> V(4);
	split(V, input, ':');
	for (int i=0;i<4;i++){
		cout << V[i] << endl;
		if (V[i])
			cout << "not empty" << endl;
	}*/
	string a,b;
	a = "2024-05-16";
	b = "2024-06-14";
	int x = a<b;
	cout << x << endl;
}

