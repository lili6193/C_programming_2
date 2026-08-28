#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
using namespace std;

const double PI=acos(-1.0);
const double eps=1e-6;

int N,F;
vector<double> vol;

bool check(double x){
	int total=0;
	for(auto v:vol){
		total+=(int)(v/x);
	}
	return total>=F+1;
}

int main(){
	cin>>N>>F;
	vol.resize(N);
	int r;
	double maxv=0;
	for(int i=0;i<N;i++){
		cin>>r;
		vol[i]=PI*r*r;
		if(vol[i]>maxv) maxv=vol[i];
	}
	
	double left=0;
	double right=maxv;
	for(int i=0;i<100;i++){
		double mid=(left+right)/2;
		if(check(mid)){
			left=mid;
		}else{
			right=mid;
		}
	}
	cout<<fixed<<setprecision(3)<<left<<endl;
	return 0;
}
