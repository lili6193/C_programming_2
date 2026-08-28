#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

string s;
string ans;
bool used[10];

void dfs(int pos){
	if(pos==(int)s.length()){
		cout<<ans<<endl;
		return ;
	}
	for(int i=0;i<(int)s.length();i++){
		if(used[i]==false){
			used[i]=true;
			ans.push_back(s[i]);
			
			dfs(pos+1);
			
			//递归完成一组排列后返回到这里，对数据进行回溯
			ans.pop_back();
			used[i]=false; 
		}
	}
}

int main(){
	cin>>s;
	dfs(0);
	return 0;
} 
