#include <iostream>
#include <string>
#include <cctype>
using namespace std;

string s;
int pos;
bool parse_or();
bool parse_and();
bool parse_not();

void skipSpace(){
	while(pos<s.size() && isspace(s[pos])){
		pos++;
	}
}

bool parse_or(){
	bool res=parse_and();
	skipSpace();
	while(pos<s.size()&&s[pos]=='|'){
		pos++;    //skip '|'
		skipSpace();
		bool t=parse_and();
		res=res||t;
		skipSpace();
	}
	return res;
}

bool parse_and(){
	bool res=parse_not();
	skipSpace();
	while(pos<s.size()&&s[pos]=='&'){
		pos++;
		skipSpace();
		bool t=parse_not();
		res=res&&t;
		skipSpace(); 
	}
	return res;
}

bool parse_not(){
	skipSpace();
	if(s[pos]=='!'){
		pos++;
		return !parse_not();
	}else if(s[pos]=='('){
		pos++;
		bool t=parse_or();
		skipSpace();
		pos++;
		return t;
	}else if(s[pos]=='V'){
		pos++;
		return true;
	}else if(s[pos]=='F'){
		pos++;
		return false;
	}
	return false;
}

bool evaluate(string line){
	s=line;
	pos=0;
	return parse_or();
}


int main(){
	string line;
	int id=1;
	while(getline(cin,line)){
		bool ans=evaluate(line);
		cout<<"Expression "<<id<<": "<<(ans?"V":"F")<<endl;
		id++;
	}
	
	return 0;
}
