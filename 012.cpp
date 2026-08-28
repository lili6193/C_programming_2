#include <iostream>
#include <algorithm>
using namespace std;

int main(){
	int k;
	cin>>k;
	int a[30];
	int dp[30];
	
	for(int i=0;i<k;i++){
		cin>>a[i];
		dp[i]=1;   //以第i枚子弹结尾，最多能拦截的导弹数量 
	}
	
	for(int i=0;i<k;i++){
		for(int j=0;j<i;j++){
			if(a[j]>=a[i]) dp[i]=max(dp[i],dp[j]+1);   //dp[j]+1把导弹i也算进去 
		}
	}
	
	int ans=0;
	for(int i=0;i<k;i++){
		ans=max(ans,dp[i]);
	}
	cout<<ans<<endl;
	return 0;
}
