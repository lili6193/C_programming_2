#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace std;


struct Interval{
	double left;
	double right;
};

bool cmp(const Interval &a,const Interval &b){
	return a.right<b.right;
}
int main(){
	int n,d;
	int caseNo=0;
	while(cin>>n>>d){
		if(n==0&&d==0) break;
		
		caseNo++;
		
		vector<Interval> seg;
		
		bool impossible=false;
		
		for(int i=0;i<n;i++){
			int x,y;
			cin>>x>>y;
			if(y>d){
				impossible=true;
			}
			double delta=sqrt(d*d-y*y);
			
			Interval s;
			s.left=x-delta;
			s.right=x+delta;
			seg.push_back(s);
		}
		
		int ans=0;
		if(!impossible){
			sort(seg.begin(),seg.end(),cmp);
			
			double radar_pos=-1e18;
			for(int i=0;i<seg.size();i++){
				if(seg[i].left>radar_pos){
					ans++;
					radar_pos=seg[i].right;
				}
			}
		}else{
			ans=-1;
		}
		cout<<"Case "<<caseNo<<": "<<ans<<endl;
	}
	
	return 0;
}
