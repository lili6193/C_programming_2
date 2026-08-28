#include <iostream>
#include <queue>
#include <vector>
#include <cstdio>
#include <cstring>
using namespace std;

struct Node{
	int fish;    //当前可钓多少条鱼 
	int id;
	Node(int f_,int i_):fish(f_),id(i_){
	}
	
	//重载<，priority_queue使用
	//如果返回true，则b排在a前面 
	bool operator<(const Node& b) const{
		if(fish!=b.fish) return fish<b.fish;
		return id>b.id;
	}
};

int n,h;

//f:指第一轮可以钓多少条鱼
//d：每一轮减少多少条鱼 
int f[30],d[30],t[30];
int max_fish;
int best_time[30];

int main(){
	

	while(cin>>n&&n!=0){
		cin>>h;
		for(int i=1;i<=n;i++) cin>>f[i];
		for(int i=1;i<=n;i++) cin>>d[i];
		for(int i=1;i<=n-1;i++) cin>>t[i];
		
		max_fish=-1;
		
		//memset(内存起始地址，设置的字节值，一共多少字节)；
		//将best_time内存每个字节都写0；
		//并不是按数组元素赋值； 
		memset(best_time,0,sizeof(best_time));
		int total_block=h*12;
		
		
		//枚举终点k：最终走到湖k就停止，不在往前走 
		for(int k=1;k<=n;k++){
			int walk=0;
			for(int i=1;i<=k-1;i++) walk+=t[i];
			
			int fish_block=total_block-walk;
			if(fish_block<=0) continue;
			
			//优先队列初始化，从鱼最多的开始 
			priority_queue<Node> q;
			for(int i=1;i<=k;i++){
				q.push(Node(f[i],i));
			}
			
			
			int cur_t[30]={0};  //当前k这个方案，每个湖可以钓多少条 
			int total=0;
			
			//开始钓鱼，每次挑鱼最多的湖钓5分钟 
			for(int step=0;step<fish_block;step++){
				Node top=q.top();  //取出堆顶：鱼最多的湖 
				q.pop();    //删除堆顶值 
				
				int now_f=top.fish;
				int idx=top.id;
				
				total+=now_f;  //钓鱼 
				cur_t[idx]+=1;  //该湖的时间块 
				
				int next_f=now_f-d[idx];
				if(next_f<0) next_f=0;
				
				q.push(Node(next_f,idx));  //更新后的湖在重新返回堆里进行排序 
			}
			
			if(total>max_fish){
				max_fish=total;
				for(int i=1;i<=n;i++){
					best_time[i]=cur_t[i];
				}
			}else if(total==max_fish){
				bool replace;
				for(int i=1;i<=n;i++){
					if(cur_t[i]>best_time[i]){
						replace=true;
						break;
					}else if(cur_t[i]<best_time[i]){
						break;
					}
				}
				if(replace){
					for(int i=1;i<=n;i++){
						best_time[i]=cur_t[i];
					}
				}
			}
		}
		


		
		for(int i=1;i<=n;i++){
			if(i>1) cout<<", ";
			cout<<best_time[i]*5;
		}
		cout<<endl;
		cout<<"Number of fish expected:"<<max_fish<<endl;
		cout<<endl;
	}
	return 0;
}
