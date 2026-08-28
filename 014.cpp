#include <iostream>
#include <string>
#include <cstring>
#include <algorithm>
using namespace std;

const int MAXN=55;
string dp[MAXN][MAXN];


string add(string a,string b){
	reverse(a.begin(),a.end());
	reverse(b.begin(),b.end());
	string res;
	int carry=0;
	int i=0;
	while(i<a.size()||i<b.size()||carry){
		int va=(i<a.size())?a[i]-'0':0;
		int vb=(i<b.size())?b[i]-'0':0;
		int sum=va+vb+carry;
		carry=sum/10;
		res.push_back(sum%10+'0');
		i++;
	}
	reverse(res.begin(),res.end());
	return res;
}
bool lessThan(string a,string b){
	if(a.size()!=b.size()) return a.size()<b.size();
	return a<b;
}
string getNum(string &s,int l,int r){
	return s.substr(l,r-l);	

}

int main(){
	int m;
	while(cin>>m){
		string s;
		cin>>s;
		int n=s.size();
		for(int i=0;i<=n;i++){
			for(int j=0;j<=m;j++){
				dp[i][j]=string(60,'9');
			}
		}
		
		//dp[i][0]：前i位，0个加号，直接截取0~i
		for(int i=0;i<=n;i++){
			dp[i][0]=getNum(s,0,i);
		}
		
		for(int j=1;j<=m;j++){
			//放j个加号 至少要有j+1个数字 
			for(int i=j+1;i<=n;i++){
				//k为枚举 加号放置的位置 
				for(int k=j;k<=i-1;k++){
					string part=getNum(s,k,i);
					string tmp=add(dp[k][j-1],part);
					if(lessThan(tmp,dp[i][j])){
						dp[i][j]=tmp;
					}
				}
			}
		}
		cout<<dp[n][m]<<endl;
	}
	
	return 0;
}
