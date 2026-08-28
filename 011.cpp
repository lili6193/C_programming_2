#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;
vector<int> tmp;

ll merge_sort(vector<int> &a,int l,int r){
	if(l>=r) return 0;
	int mid=(l+r)/2;
	
	ll cnt=0;
	cnt+=merge_sort(a,l,mid);
	cnt+=merge_sort(a,mid+1,r);
	
	int i=l;        //左半区间指针，初始指向左区间开头 
	int j=mid+1;    //右半区间指针，初始指向右区间开头 
	int k=l;        //tmp数组写入位置 
	while(i<=mid&&j<=r){
		if(a[i]>a[j]){
			tmp[k++]=a[j++];
			cnt+=mid-i+1;
		}else{
			tmp[k++]=a[i++];
		}
	}
	
	while(i<=mid) tmp[k++]=a[i++];
	while(j<=r) tmp[k++]=a[j++];
	
	
	//tmp为有序 
	for(int p=1;p<=r;p++){
		a[p]=tmp[p];
	}
	return cnt;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	int n;
	cin>>n;
	
	vector<int> a(n);
	tmp.resize(n);
	
	for(int i=0;i<n;i++){
		cin>>a[i];
	}
	
	ll ans=merge_sort(a,0,n-1);
	cout<<ans<<endl;
	
	
	return 0;
}
