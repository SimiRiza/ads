#include<stdio.h>
#include<stdlib.h>
int arr[100][100],vis[100],q[100],n;
int main(){
    int m,s,u,v;
    scanf("%d %d",&n,&m);
    for(int i=0;i<m;i++){
        scanf("%d %d",&u,&v);
        arr[u][v]=arr[v][u]=1;
} scanf("%d",&s);
    int f=0,r=0;
    q[r++]=s;
    vis[s]=1;
    while(f<r){
        int ver= q[f++];
        printf("%d ",ver);
        for(int i=0;i<n;i++){
            if(arr[ver][i]==1 && vis[i]==0){
                q[r++]=i;
                vis[i]=1;
            }
    }

}
}

