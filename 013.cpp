#include <iostream>
#include <string>
#include <cstring>
using namespace std;

const int MAX=205;
bool dp[MAX][MAX];

int main(){
	int T;
	cin>>T;
	for(int caseNo=1;caseNo<=T;caseNo++){
		string a,b,c;
		cin>>a>>b>>c;
		int la=a.size();
		int lb=b.size();
		
		memset(dp,0,sizeof(dp));
		dp[0][0]=true;
		
		for(int i=0;i<=la;i++){
			for(int j=0;j<=lb;j++){
				if(i==0&&j==0) continue;
				bool ok1=false,ok2=false;
				if(i>0 && dp[i-1][j] && a[i-1]==c[i+j-1]) ok1=true;   //最后一个字母来自a 
				if(j>0 && dp[i][j-1] && b[j-1]==c[i+j-1]) ok2=true;   //最后一个字母来自b
				dp[i][j]=ok1||ok2; 
			}
		} 
		cout<<"Data set "<<caseNo<<": ";
		if(dp[la][lb]) cout<<"yes"<<endl;
		else cout<<"no"<<endl;
	}
	return 0;
}
