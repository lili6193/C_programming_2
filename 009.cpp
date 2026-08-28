#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MAXN=100010;
vector<int> cost(MAXN);

int N,M;

bool check(int limit){
	int groups=1;
	int sum=0;
	for(int i=0;i<N;i++){
		if(sum+cost[i]>limit){
			groups++;
			sum=cost[i];
		}else{
			sum+=cost[i];
		}
	}
	return groups<=M;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	cin>>N>>M;
	int left=0;
	int right=0;
	for(int i=0;i<N;i++){
		cin>>cost[i];
		right+=cost[i];
		left=max(left,cost[i]);
	} 
	
	int ans=0;
	while(left<=right){
		int mid=left+(right-left)/2;
		if(check(mid)){
			ans=mid;
			right=mid-1;
		}else{
			left=mid+1;
		}
	}
	cout<<ans<<endl;
	return 0;
}
