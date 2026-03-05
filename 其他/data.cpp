#include<bits/stdc++.h>
using namespace std;
int n,m,cnt,fa[100015];
int zhao(int xx){
	if(fa[xx]==xx) return xx;
	else return zhao(fa[xx]);
}
int Random(int mod) {// 生成一个范围为 [1, mod] 的随机整数
    return rand() % mod + 1;
}
int main(){//随机生成树 的深度为/sqrt{n}
	srand(time(0)); // 使用当前时间作为随机种子
   	int n = Random(10); // n ∈ [1, 10]
	printf("%d\n",n);
	for(int i=1;i<=n;i++){
		fa[i]=i;
	}
	while(cnt<n-1){
		int x=rand()%n+1,y=rand()%n+1;
		int x1=zhao(x),y1=zhao(y);
		if(x1!=y1){
			fa[x1]=y1,cnt++;
			printf("%d %d\n",x,y);
		}
	}
	return 0;
}
