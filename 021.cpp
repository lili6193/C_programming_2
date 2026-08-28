#include <iostream>
#include <queue>
#include <cstring>
using namespace std;

struct Node{
	int x,y;
	int tk;
	int time;
}; 

const int dx[]={-1,1,0,0};
const int dy[]={0,0,-1,1};

char mp[205][205];
bool vis[205][205][10];

int M,N,T;

int main(){
	cin>>M>>N>>T;
	int sx,sy;
	for(int i=0;i<M;i++){
		cin>>mp[i];
		for(int j=0;j<N;j++){
			if(mp[i][j]=='@'){
				sx=i;
				sy=j;
			}
		} 
	}
	queue<Node> q;
	memset(vis,0,sizeof(vis));
	q.push({sx,sy,T,0});
	vis[sx][sy][T]=true;
	
	int ans=-1;
	while(!q.empty()){
		Node cur=q.front();
		q.pop();
		
		if(mp[cur.x][cur.y]=='+'){
			ans=cur.time;
			break;
		}
		for(int d=0;d<4;d++){
			int nx=cur.x+dx[d];
			int ny=cur.y+dy[d];
			
			if(nx<0 || nx>=M || ny<0 || ny>=N) continue;
			
			int new_tk=cur.tk;
			if(mp[nx][ny]=='#'){
				if(cur.tk<=0) continue;
				new_tk=cur.tk-1;
			}
			
			if(!vis[nx][ny][new_tk]){
				vis[nx][ny][new_tk]=true;
				q.push({nx,ny,new_tk,cur.time+1});
			}
			
		}
	}
	cout<<ans<<endl;
	
	return 0;
}
