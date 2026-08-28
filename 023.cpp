#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <cstdio>
using namespace std;

const int MAXN=105;

const string ops[] = {"FILL(1)","FILL(2)","DROP(1)","DROP(2)","POUR(1,2)","POUR(2,1)"};

struct State{
	int a,b;
	State(int a_,int b_):a(a_),b(b_){
	}
};


int A,B,C;
bool vis[MAXN][MAXN];
int preA[MAXN][MAXN],preB[MAXN][MAXN];
int op[MAXN][MAXN];

int main(){
	cin>>A>>B>>C;
	queue<State> q;
	q.push(State(0,0));
	vis[0][0]=true;
	preA[0][0]=-1;
	preB[0][0]=-1;
	
	bool found=false;
	int endA,endB;
	
	while(!q.empty()){
		State cur=q.front();
		q.pop();
		int a=cur.a;
		int b=cur.b;
		
		if(a==C||b==C){
			found=true;
			endA=a;
			endB=b;
			break;
		}
		
		//装满的前提是这杯水没有满
		if(!vis[A][b]){
			vis[A][b]=true;
			preA[A][b]=a;
			preB[A][b]=b;
			op[A][b]=0;
			q.push(State(A,b));
		} 
		if(!vis[a][B]){
			vis[a][B]=true;
			preA[a][B]=a;
			preB[a][B]=b;
			op[a][B]=1;
			q.push(State(a,B));
		} 
		
		if(!vis[0][b]){
			vis[0][b]=true;
			preA[0][b]=a;
			preB[0][b]=b;
			op[0][b]=2;
			q.push(State(0,b));
		}
		if(!vis[a][0]){
			vis[a][0]=true;
			preA[a][0]=a;
			preB[a][0]=b;
			op[a][0]=3;
			q.push(State(a,0));
		}
		
		int pour=min(a,B-b);
		int na4=a-pour;
		int nb4=b+pour;
		if(!vis[na4][nb4]){
			vis[na4][nb4]=true;
			preA[na4][nb4]=a;
			preB[na4][nb4]=b;
			op[na4][nb4]=4;
			q.push(State(na4,nb4));
		}
		
		int pour2=min(b,A-a);
		int na5=a+pour2;
		int nb5=b-pour2;
		if(!vis[na5][nb5]){
			vis[na5][nb5]=true;
			preA[na5][nb5]=a;
			preB[na5][nb5]=b;
			op[na5][nb5]=5;
			q.push(State(na5,nb5));
		}
	}
	
	if(!found){
		cout<<"impossible"<<endl;
	}else{
		vector<int> pathop;
		int ca=endA,cb=endB;
		while(ca!=0 || cb!=0){
			pathop.push_back(op[ca][cb]);
			int ta=preA[ca][cb];
			int tb=preB[ca][cb];
			ca=ta;
			cb=tb;
		}
		reverse(pathop.begin(),pathop.end());
		
		cout<<pathop.size()<<endl;
		for(int id:pathop){
			cout<<ops[id]<<endl;
		}
	}
	
	return 0;
} 
