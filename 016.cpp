#include <iostream>
#include <algorithm>
using namespace std;

const int MAXN=13000;
int dp[MAXN];

int main(){
	int N,M;
	cin>>N>>M;
	for(int i=0;i<N;i++){
		int w,d;
		cin>>w>>d;
		for(int j=M;j>=w;j--){
			dp[j]=max(dp[j],dp[j-w]+d);
		}
	}
	cout<<dp[M]<<endl;
	return 0;
}
