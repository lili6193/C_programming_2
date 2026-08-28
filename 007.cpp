#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>
using namespace std;

bool check(const vector<int>&pos,int C,int d){
	int cnt=1;
	int last=pos[0];
	for(int i=1;i<pos.size();i++){
		if(pos[i]-last>=d){
			cnt++;
			last=pos[i];
			if(cnt>=C) return true;
		}
	}
	return cnt>=C;
}

int main(){
	
	int N,C;
	scanf("%d%d",&N,&C);
	
	vector<int> pos(N);
	for(int i=0;i<N;i++){
		scanf("%d",&pos[i]);
	}
	sort(pos.begin(),pos.end());
	
	int left=1;            //猜测距离的下界 
	int right=pos.back()-pos[0];  //猜测距离的上界 
	int ans=0;
	
	while(left<=right){
		int mid=left+(right-left)/2;
		if(check(pos,C,mid)){
			ans=mid;
			left=mid+1;   //可行的话，就在可行的基础中提高下界 
		}else{
			right=mid-1;   //不可行 就减少上界 
		}
	}
	printf("%d\n",ans);
	return 0;
	return 0;
}
