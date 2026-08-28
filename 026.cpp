#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
	int n;
	while(cin>>n&&n!=0){
		vector<int> tian(n),king(n);
		for(int i=0;i<n;i++) cin>>tian[i];
		for(int i=0;i<n;i++) cin>>king[i];
		
		sort(tian.begin(),tian.end());
		sort(king.begin(),king.end());
		
		int tj_min=0,tj_max=n-1;
		int k_min=0,k_max=n-1;
		int money=0;
		
		while(tj_min<=tj_max){
			if(tian[tj_max]>king[k_max]){
				money+=200;
				tj_max--;
				k_max--;
			}else if(tian[tj_max]<king[k_max]){
				money-=200;
				tj_min++;
				k_max--;
			}else{
				if(tian[tj_min]>king[k_min]){
					money+=200;
					tj_min++;
					k_min++;
				}else{
					if(tian[tj_min]<king[k_max]) money-=200;
					tj_min++;
					k_max--;
				}
			}
		}
		cout<<money<<endl;
	}
	
	return 0;
}
