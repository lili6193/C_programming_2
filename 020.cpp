#include <iostream>
#include <cstring>
using namespace std;

int n,k;
char mp[10][10];
bool colUsed[10];
int ans;

void dfs(int row,int cnt){
	if(cnt==k){
		ans++;
		return;
	}
	
	//每行都尝试完了 此路不通 
	if(row==n) return;
	
	//先执行这个方案 此行不放 
	dfs(row+1,cnt);
	
	//在执行这个方案 此行尝试放 
	for(int col=0;col<n;col++){
		if(mp[row][col]=='#' && !colUsed[col]){
			colUsed[col]=true;
			dfs(row+1,cnt+1);
			//此方案结束后 回溯清理标记 
			colUsed[col]=false;
		}
	}
}

int main(){
	while(cin>>n>>k){
		if(n==-1&&k==-1) break;
		for(int i=0;i<n;i++){
			cin>>mp[i];
		}
		memset(colUsed,0,sizeof(colUsed));
		ans=0;
		dfs(0,0);
		cout<<ans<<endl;
	}
	
	return 0;
}
