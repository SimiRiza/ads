#include<stdio.h>
#include<stdlib.h>
# define max 100
 struct graph {
    int n;
    int adj [max][max];
    int v[max];
 };
 int main(){
    int n; printf("Enter number of vertices: ");
    scanf("%d",&n);
    int m; printf("Enter number of edges: ");
    scanf("%d",&m);
    struct graph g;
    g.n=n;
    for(int i=0;i<n;i++){
        g.v[i]=0;
        for(int j=0;j<n;j++){
            g.adj[i][j]=0;
    }
 }  
    printf("Enter edges (u v) format:\n");
     for(int i=0;i<m;i++){
          int u,v;
          scanf("%d %d",&u,&v);
          g.adj[u][v]=1;
          g.adj[v][u]=1;
     }
      int st; printf("Enter starting vertex:");
      scanf("%d",&st);
     int q[max],f=0,r=0;
     q[r++]=st;
        g.v[st]=1;
        printf("BFS Traversal: \n");
        while(f<r){
            int v=q[f++];
             printf("%d " , v);
            for(int i=0;i<g.n;i++){
                if(g.adj[v][i]==1 && g.v[i]==0){
                    q[r++]=i;
                    g.v[i]=1;
                }
            }
        }
    
}
    

