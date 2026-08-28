#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve(int n){

	if(n==0){
		cout<<"2(0)";

	}else if(n==1){
		cout<<"2";

	}else{
		bool first=true;
		for(int i=15;i>=0;i--){
		if(n&(1<<i)){
			if(!first) cout<<"+";
			
			if(i==0)
			{
			    cout<<"2(0)";
			}
			else if(i==1)
			{
			    cout<<"2";
			}
			else
			{
			    cout<<"2(";
			    solve(i);
			    cout<<")";
			}
			
			first=false;

		} 
	}
	}
}

int main(){
	int n;
	cin>>n;
	solve(n);
	
} 
