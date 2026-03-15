#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define ROWS 70
#define COLS 70
#define SIZE (ROWS*COLS)

typedef struct {
    int r, c;
} Node;

int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};

int in_bounds(int r, int c){ return r>=0 && r<ROWS && c>=0 && c<COLS; }
int idx(int r, int c){ return r*COLS + c; }
void rc_from_idx(int id, int *r, int *c){ *r = id / COLS; *c = id % COLS; }

int manhattan(int r1, int c1, int r2, int c2){
    return abs(r1 - r2) + abs(c1 - c2);
}

int main(){
    srand((unsigned) time(NULL));
    int density_choice;
    printf("Enter obstacle density (1=low, 2=medium, 3=high): ");
    if(scanf("%d", &density_choice)!=1) return 0;
    double density = 0.12;
    if(density_choice==1) density = 0.12;
    else if(density_choice==2) density = 0.22;
    else if(density_choice==3) density = 0.34;
    else { printf("Invalid choice. Using medium.\n"); density = 0.22; }

    int sr, sc, gr, gc;
    printf("Enter start row and col (0-69) separated by space: ");
    if(scanf("%d %d", &sr, &sc)!=2) return 0;
    printf("Enter goal row and col (0-69) separated by space: ");
    if(scanf("%d %d", &gr, &gc)!=2) return 0;

    if(!in_bounds(sr,sc) || !in_bounds(gr,gc)){ printf("Start/goal out of bounds.\n"); return 0; }

    unsigned char grid[SIZE];
    for(int i=0;i<SIZE;i++) grid[i]=0;

    for(int r=0;r<ROWS;r++){
        for(int c=0;c<COLS;c++){
            if((r==sr && c==sc) || (r==gr && c==gc)) continue;
            double rv = (double)rand() / RAND_MAX;
            if(rv < density) grid[idx(r,c)] = 1;
        }
    }

    int g[SIZE], f[SIZE], parent[SIZE], open_flag[SIZE], closed[SIZE];
    for(int i=0;i<SIZE;i++){
        g[i] = INT_MAX;
        f[i] = INT_MAX;
        parent[i] = -1;
        open_flag[i] = 0;
        closed[i] = 0;
    }

    int start = idx(sr,sc), goal = idx(gr,gc);
    g[start] = 0;
    f[start] = manhattan(sr,sc,gr,gc);
    open_flag[start] = 1;

    clock_t t0 = clock();
    int nodes_expanded = 0;
    int found = 0;

    while(1){
        int current = -1;
        int bestf = INT_MAX;
        for(int i=0;i<SIZE;i++){
            if(open_flag[i] && !closed[i]){
                if(f[i] < bestf){
                    bestf = f[i];
                    current = i;
                }
            }
        }
        if(current==-1) break;
        if(current == goal){
            found = 1;
            break;
        }

        open_flag[current] = 0;
        closed[current] = 1;
        nodes_expanded++;

        int cr, cc;
        rc_from_idx(current, &cr, &cc);

        for(int k=0;k<4;k++){
            int nr = cr + dr[k];
            int nc = cc + dc[k];
            if(!in_bounds(nr,nc)) continue;
            int nid = idx(nr,nc);
            if(grid[nid]) continue;
            if(closed[nid]) continue;
            int tentative_g = g[current] + 1;
            if(tentative_g < g[nid]){
                g[nid] = tentative_g;
                parent[nid] = current;
                f[nid] = g[nid] + manhattan(nr,nc,gr,gc);
                open_flag[nid] = 1;
            }
        }
    }

    double elapsed = (double)(clock() - t0) / CLOCKS_PER_SEC;

    if(!found){
        printf("No path found. Nodes expanded: %d. Time: %.4f s\n", nodes_expanded, elapsed);
        return 0;
    }

    int path_len = 0;
    int cur = goal;
    int path_nodes[SIZE];
    while(cur != -1){
        path_nodes[path_len++] = cur;
        if(cur == start) break;
        cur = parent[cur];
    }

    
    char out[ROWS][COLS];
    for(int r=0;r<ROWS;r++){
        for(int c=0;c<COLS;c++){
            if(grid[idx(r,c)]) out[r][c] = '#';
            else out[r][c] = '.';
        }
    }
    
    for(int i=0;i<path_len;i++){
        int rr, cc;
        rc_from_idx(path_nodes[i], &rr, &cc);
        if(path_nodes[i] == start) out[rr][cc] = 'S';
        else if(path_nodes[i] == goal) out[rr][cc] = 'G';
        else out[rr][cc] = '*';
    }

    printf("Path found. Path length (moves): %d\n", path_len-1);
    printf("Nodes expanded: %d\n", nodes_expanded);
    printf("Computation time: %.6f seconds\n\n", elapsed);

    int minr=ROWS, minc=COLS, maxr=0, maxc=0;
    for(int i=0;i<path_len;i++){
        int rr, cc;
        rc_from_idx(path_nodes[i], &rr, &cc);
        if(rr<minr) minr=rr;
        if(cc<minc) minc=cc;
        if(rr>maxr) maxr=rr;
        if(cc>maxc) maxc=cc;
    }
    int margin = 5;
    minr = (minr - margin >=0)? minr-margin : 0;
    minc = (minc - margin >=0)? minc-margin : 0;
    maxr = (maxr + margin < ROWS)? maxr+margin : ROWS-1;
    maxc = (maxc + margin < COLS)? maxc+margin : COLS-1;

    printf("Cropped map view (rows %d..%d, cols %d..%d):\n", minr, maxr, minc, maxc);
    for(int r=minr;r<=maxr;r++){
        for(int c=minc;c<=maxc;c++){
            putchar(out[r][c]);
        }
        putchar('\n');
    }

    printf("\nPath (start -> goal):\n");
    for(int i=path_len-1;i>=0;i--){
        int rr, cc;
        rc_from_idx(path_nodes[i], &rr, &cc);
        printf("(%d,%d)", rr, cc);
        if(i>0) printf(" -> ");
    }
    printf("\n");

    return 0;
}
