#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std; 

const int INF=0x3f3f3f3f;
int dp[22][22][22];

int dfs(int w,int h,int k){
	if(dp[w][h][k]!=-1){
		return dp[w][h][k];
	}
	if(k==1){
		return dp[w][h][k]=w*h;
	}
	
	int res=INF;
	for(int a=1;a<w;a++){
		for(int t=1;t<k;t++){
			int v1=dfs(a,h,t);
			int v2=dfs(w-a,h,k-t);
			res=min(res,max(v1,v2));
		}
	}
	for(int b=1;b<h;b++){
		for(int t=1;t<k;t++){
			int v1=dfs(w,b,t);
			int v2=dfs(w,h-b,k-t);
			res=min(res,max(v1,v2));
		}
	}
	return dp[w][h][k]=res;
}


int main(){
	int w,h,m;
	while(cin>>w>>h>>m){
		if(w==0&&h==0&m==0) break;
		memset(dp,-1,sizeof(dp));
		cout<<dfs(w,h,m)<<endl;
	}
	
	return 0;
}
