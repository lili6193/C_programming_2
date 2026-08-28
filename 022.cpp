#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

struct Point{
	int x,y;
	Point(int x_ =0,int y_ =0):x(x_),y(y_){
		
	}
};

int maze[5][5];
bool vis[5][5]={false};
Point pre[5][5];

int dx[]={-1,1,0,0};
int dy[]={0,0,-1,1};

int main(){
	for(int i=0;i<5;i++){
		for(int j=0;j<5;j++){
			cin>>maze[i][j];
		}
	}
	
	queue<Point> q;
	q.push(Point(0,0));
	vis[0][0]=true;
	pre[0][0]=Point(-1,-1);
	
	while(!q.empty()){
		Point cur=q.front();
		q.pop();
		int x=cur.x;
		int y=cur.y;
		
		if(x==4&&y==4){
			break;
		}
		
		for(int d=0;d<4;d++){
			int nx=x+dx[d];
			int ny=y+dy[d];
			if(nx>=0&&nx<5 && ny>=0&&ny<5 && !vis[nx][ny] && maze[x][y]==0){
				vis[nx][ny]=true;
				pre[nx][ny]=Point(x,y);
				q.push(Point(nx,ny));
			}
		}
	}	
	
	vector<Point> path;
	Point p(4,4);
	while(p.x!=-1){
		path.push_back(p);
		p=pre[p.x][p.y];
	}
	reverse(path.begin(),path.end());
	
	for(auto &pt:path){
		printf("(%d,%d)\n",pt.x,pt.y);
	}
	return 0;
}
