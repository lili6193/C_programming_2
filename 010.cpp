#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//l:left r:right
//降序partition：>=pivot放左边，<=pivot放右边
int partition(vector<int> & a,int l,int r){
	
	//选择最左边为基准值 
	int pivot=a[l];
	while(l<r){
		//从右往左找，找一个>pivot的数 
		while(l<r && a[r]<=pivot) r--;
		a[l]=a[r];
		while(l<r && a[l]>=pivot) l++;
		a[r]=a[l];
		
	}
	a[l]=pivot;
	return l;
}

void quick_select(vector<int> & a, int l,int r,int k){
	if(l>=r) return;
	int pos=partition(a,l,r);
	if(pos==k-1){
		return;
	}else if(pos>k-1){
		quick_select(a,l,pos-1,k);
	}else{
		quick_select(a,pos+1,r,k-(pos+1));
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	int n;
	cin>>n;
	
	vector<int> a(n);
	for(int i=0;i<n;i++) cin>>a[i];
	
	int k;
	cin>>k;
	
	quick_select(a,0,n-1,k);
	sort(a.begin(),a.begin()+k,greater<int>());
	
	for(int i=0;i<k;i++){
		cout<<a[i]<<'\n';
	}
	return 0;
}
