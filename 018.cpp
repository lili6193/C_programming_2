#include <iostream>
#include <cstring>
using namespace std;

int W,H;
char mp[25][25];
bool vis[25][25];
int cnt;

int dx[]={-1,1,0,0};
int dy[]={0,0,-1,1};

void dfs(int x,int y){
	vis[x][y]=true;
	cnt++;
	for(int d=0;d<4;d++){
		int nx=x+dx[d];
		int ny=y+dy[d];
		if(nx>=0&&nx<H && ny>=0&&ny<W && !vis[nx][ny] && mp[nx][ny]!='#'){
			dfs(nx,ny);
		}
	}
}

int main(){
	while(cin>>W>>H && (W!=0||H!=0)){
		int sx,sy;
		for(int i=0;i<H;i++){
			cin>>mp[i];
			for(int j=0;j<W;j++){
				if(mp[i][j]=='@'){
					sx=i;sy=j;
				}
			}
		}
		
		memset(vis,0,sizeof(vis));
		cnt=0;
		dfs(sx,sy);
		cout<<cnt<<endl;
	}
	return 0;
}
