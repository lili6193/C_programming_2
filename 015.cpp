#include <iostream>
#include <cstring>
using namespace std;
const int MAX = 55;


int dp1[MAX][MAX];
int dp2[MAX][MAX];
int dp3[MAX][MAX];

void pre(){
	//dp1
	memset(dp1,0,sizeof(dp1));
	dp1[0][0]=1;
	for(int i=1;i<=50;i++){
		for(int j=1;j<=i;j++){
			dp1[i][j]=dp1[i-1][j-1]+dp1[i-j][j];
		}
	}
	
	//dp2
	memset(dp2,0,sizeof(dp2));
	dp2[0][0]=1;
	for(int i=1;i<=50;i++) dp2[0][i]=1;
	for(int i=0;i<=50;i++){
		for(int j=1;j<=50;j++){
			dp2[i][j]=dp2[i][j-1];
			if(i-j>=0) dp2[i][j]+=dp2[i-j][j-1];
		}
	}
	
	//dp3
	memset(dp3,0,sizeof(dp3));
	dp3[0][0]=1;
	for(int i=1;i<=50;i++) dp3[0][i]=1;
	for(int i=1;i<=50;i++){
		for(int j=1;j<=50;j++){
			if(j%2==0) dp3[i][j]=dp3[i][j-1];
			else{
				dp3[i][j]=dp3[i][j-1];  //不选j
				if(i-j>=0) dp3[i][j]+=dp3[i-j][j]; //可以重复 
			}
		}
	}
} 

int main(){
	pre();
	int N,K;
	while(cin>>N>>K){
		cout<<dp1[N][K]<<endl;
		cout<<dp2[N][N]<<endl;
		cout<<dp3[N][N]<<endl;
	}
	return 0;
}
