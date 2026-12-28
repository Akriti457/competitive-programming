#include<bits/stdc++.h>
using namespace std;
vector<vector<int>>sparse;
int findLog(int n){
    int k=0;
    while((1<<(k+1))<=n)k++;
    return k;
}
void build_SparseTable(int n,vector<int>arr){
    int row = findLog(n)+1;
    sparse.resize(row,vector<int>(n));
    for(int i=0; i<n; i++)sparse[0][i]=arr[i];
    for(int i=1; i<row; i++){
        for(int j=0; j+(1<<i)<=n; j++){
             sparse[i][j] = min( sparse[i-1][j],  sparse[i-1][j+(1<<(i-1))]);
        }
    }
}
int query(int L, int R) {   // inclusive, 0-indexed
        int k = findLog(R-L+1);
        return min(sparse[k][L], sparse[k][R-(1<<k)+1]);
    }
int main(){
       int n = 6;
       vector<int>arr={5, 2, 8, 6, 3, 7};
       /*
    j=0	j=1	j=2 j=3	j=4	j=5
	5	2	8	6	3	7
	2	2	6	3	3	
	2	2	3
        3 5// 1
        sparse[1][3]-sparse[1][2]=3
       */
build_SparseTable(n, arr);
cout << query(3, 5) << endl;   // 3
cout << query(1, 5) << endl;   // 2
    return 0;
}