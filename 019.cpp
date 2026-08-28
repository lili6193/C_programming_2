#include <iostream>
#include <cstring>
#include <string>
using namespace std;

int dx[]={-2,-2,-1,-1,1,1,2,2};
int dy[]={-1,1,-2,2,-2,2,-1,1};

bool vis[30][30];
int p,q;
bool found;
string path;

void dfs(int x,int y,int step){
	if(found) return;
	vis[x][y]=true;
	path+=(char)('A'+y);
	path+=(char)('1'+x);
	
	if(step==p*q){
		found=true;
		return;
	}
	
	for(int d=0;d<8;d++){
		int nx=x+dx[d];
		int ny=y+dy[d];
		
		if(nx>=0 && nx<p && ny>=0 && ny<q && !vis[nx][ny]){
			dfs(nx,ny,step+1);
			if(found) return;
		}
	}
	
	//8个方向都走不通，则回溯 
	path.pop_back();
	path.pop_back();
	vis[x][y]=false;
}

int main(){
	int n;
	cin>>n;
	for(int caseNo=1;caseNo<=n;caseNo++){
		cin>>p>>q;
		memset(vis,0,sizeof(vis));
		found=false;
		path="";
		
		dfs(0,0,1);
		
		cout<<"Scenario #"<<caseNo<<":"<<endl;
		if(found){
			cout<<path<<endl;
		}else{
			cout<<"impossible"<<endl;
		} 
		cout<<endl;
	}
	
	
	return 0;
}
