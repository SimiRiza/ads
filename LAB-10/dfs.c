#include<stdio.h>
#include<stdlib.h>

int arr[100][100], vis[100], n;

void dfs(int ver){
    vis[ver]=1;
    printf("%d ", ver);
    for(int i=0;i<n;i++){
        if(vis[i]==0 && arr[ver][i]==1){
            dfs(i);
    }
}}
int main(){
    int m, u, v, s;
    scanf("%d %d", &n, &m);
    for(int i=0;i<m;i++){
        scanf("%d %d", &u, &v);
        arr[u][v]=1;
    }
    scanf("%d", &s);
    dfs(s);
}
