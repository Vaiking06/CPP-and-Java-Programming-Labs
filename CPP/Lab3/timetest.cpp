#include<bits/stdc++.h>
#include<chrono>
#include<ctime>
using namespace std;

int main(){
	auto s = chrono::system_clock::now();
	time_t mytime = chrono::system_clock::to_time_t(s);
	cout << ctime(&mytime) << endl;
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
	cout << month << date << hours << mins << year << endl;
	string D = year + "-" + m + "-" + date;
	cout << D << endl;
}
