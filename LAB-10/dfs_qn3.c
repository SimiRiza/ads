#include<stdio.h>
#include<stdlib.h>

int arr[100][100], vis[100], n;

void dfs(int ver){
    vis[ver] = 1;
    printf("%d ", ver);

    for(int i = 0; i < n; i++){
        if(arr[ver][i] == 1 && vis[i] == 0){
            dfs(i);
        }
    }
}

int main(){
    int start;
    scanf("%d", &n);   // read number of vertices

    // read adjacency matrix
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            scanf("%d", &arr[i][j]);
        }
    }

    scanf("%d", &start);  // starting vertex

    dfs(start);

    return 0;
}
