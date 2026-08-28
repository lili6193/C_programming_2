#include <memory>
#include <string>
#include <cstring>
#include <iostream>

using namespace std;

void change(string &s,int i){
	if(i-1>=0){
		s[i-1]=(s[i-1]=='1')?'0':'1';
	}
	if(i+1<s.length()){
		s[i+1]=(s[i+1]=='1')?'0':'1';
	}
	s[i]=(s[i]=='1')?'0':'1';
} 

int solve(string start,string target,bool first){
	string s=start;
	int cnt=0;
	
	if(first){
		change(s,0);
		cnt++;
	}
	for(int i=1;i<s.length();i++){
			if(s[i-1]!=target[i-1]){
				change(s,i);
				cnt++;
			}
	}
	if(s==target) return cnt;
	else return 9999;
}
int main()
{
	string in;
	string out;
	cin>>in;
	cin>>out;
	
	int result1=solve(in,out,false);
	int result2=solve(in,out,true);
	int result=min(result1,result2);
	if(result==9999) cout<<"impossible";
	else cout<<result;

	//change(in,1);
	//cout<<in;
	return 0;
}
