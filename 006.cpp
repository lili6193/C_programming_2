#include <iostream>
using namespace std;

int f(int n,int m){
	if(n==0){
		return 1;
	}else if(n==1){
		return 1;
	}
	
	if(m==1) return 1;
	if(n<m) return f(n,n);
	if(n==m) return 1+f(n,m-1);
	if(n>m) return f(n-m,m)+f(n,m-1);
	
}

int main(){
	int n;
	while(cin>>n){
		cout<<f(n,n)<<endl;
	}
	
	return 0;
}
