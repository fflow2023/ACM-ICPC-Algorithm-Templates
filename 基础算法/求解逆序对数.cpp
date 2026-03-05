/* 归并排序：分治算法，O(nlogn)时间复杂度，可统计逆序对 */
#include<bits/stdc++.h>
using namespace std;
#define N 1000005
int a[N],b[N]; // b为辅助数组
int cnt=0; // 逆序对计数器

void merge_sort(int l,int r){
    if(r>l){ // 递归终止条件
        int mid=(r+l)/2;
        int i=l; // 辅助数组指针
        int p=l,q=mid+1; // 左右子数组指针
        merge_sort(l,mid); // 递归左半部分
        merge_sort(mid+1,r); // 递归右半部分
        while(p<=mid||q<=r){ // 合并过程
            if(q>r||(p<=mid&&a[p]<=a[q])){ // 左半元素放入辅助数组
                b[i++]=a[p++];
            }else{ // 右半元素放入辅助数组
                b[i++]=a[q++];
                cnt+=mid-p+1; // 统计逆序对
            }
        }
        for(i=l;i<=r;i++) a[i]=b[i]; // 拷贝回原数组
    }      
}

int main(){
    int n;
    while(cin>>n){
        cnt=0; // 重置计数器
        for(int i=1;i<=n;i++) cin>>a[i];
        merge_sort(1,n);
        for(int i=1;i<=n;i++) cout<<a[i]<<" ";
        cout<<"逆序对数："<<cnt<<endl; 
    }
    return 0;
}

/* 树状数组求逆序对：离散化+树状数组，O(nlogn)时间复杂度 */
#include <bits/stdc++.h>
#define N 500050
typedef long long ll;
using namespace std;

struct Tr {
    ll num; // 原始位置
    ll j;   // 离散化后的值
};

ll n;
Tr tr[N];
ll inp[N]; // 树状数组

ll lowbit(ll x) { return x & -x; }

bool mycmp(Tr x, Tr y) { // 按值降序，同值按位置降序
    return x.j > y.j || (x.j == y.j && x.num > y.num);
}

ll fid(ll x) { // 查询前缀和
    ll t = 0;
    while (x) t += inp[x], x -= lowbit(x);
    return t;
}

void add(ll x) { // 单点更新
    while (x <= n) inp[x]++, x += lowbit(x);
}

int a[200005];
bool p[200005];

int main() {
    cin.tie(0)->ios::sync_with_stdio(0);
    cin >> n;
    // 离散化处理
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if (p[a[i] + 1]) a[i]++; // 处理重复值
        p[a[i]] = 1;
    }
    // 准备树状数组
    for (int i = 1; i <= n; i++) {
        tr[i].num = i;
        tr[i].j = a[i];
    }
    // 排序后统计逆序对
    ll ans = 0;
    sort(tr + 1, tr + n + 1, mycmp);
    for (int i = 1; i <= n; i++) {
        ll k = tr[i].num;
        ans += fid(k); // 查询比当前元素大的已处理元素数
        add(k);        // 将当前元素加入树状数组
    }
    cout << ans;
    return 0;
}