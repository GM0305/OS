/* disk_sched.c
   Simple simulator for LOOK, C-LOOK, SCAN, C-SCAN
   Compile: gcc disk_sched.c -o disk_sched
*/
#include <stdio.h>
#include <stdlib.h>

void sort(int a[], int n){ for(int i=0;i<n-1;i++) for(int j=i+1;j<n;j++) if(a[i]>a[j]){int t=a[i];a[i]=a[j];a[j]=t;} }

int absdiff(int a,int b){ return a>b? a-b: b-a; }

void simulate(int req[], int n, int head, int disk_end, int type){
    // type: 0=LOOK,1=C-LOOK,2=SCAN,3=C-SCAN
    int left[100], right[100], nl=0, nr=0;
    for(int i=0;i<n;i++){
        if(req[i] < head) left[nl++] = req[i];
        else right[nr++] = req[i];
    }
    sort(left,nl); sort(right,nr);
    int cur = head; long total=0;
    printf("Order: ");
    if(type==0){ // LOOK: go right then reverse
        for(int i=0;i<nr;i++){ printf("%d ", right[i]); total += absdiff(cur,right[i]); cur = right[i]; }
        for(int i=nl-1;i>=0;i--){ printf("%d ", left[i]); total += absdiff(cur,left[i]); cur = left[i]; }
    } else if(type==1){ // C-LOOK: right then jump to left (jump not counted)
        for(int i=0;i<nr;i++){ printf("%d ", right[i]); total += absdiff(cur,right[i]); cur = right[i]; }
        if(nl>0){ cur = left[0]; printf("%d ", left[0]); total += absdiff(left[0], left[0]); /* no jump counted */ 
            for(int i=1;i<nl;i++){ total += absdiff(cur, left[i]); cur = left[i]; printf("%d ", cur); }
        }
    } else if(type==2){ // SCAN: go to end then reverse
        for(int i=0;i<nr;i++){ printf("%d ", right[i]); total += absdiff(cur,right[i]); cur = right[i]; }
        total += absdiff(cur, disk_end); cur = disk_end; printf("%d ", disk_end);
        for(int i=nl-1;i>=0;i--){ printf("%d ", left[i]); total += absdiff(cur,left[i]); cur = left[i]; }
    } else { // C-SCAN: go to end, jump to 0 (jump not counted), then service from start
        for(int i=0;i<nr;i++){ printf("%d ", right[i]); total += absdiff(cur,right[i]); cur = right[i]; }
        total += absdiff(cur, disk_end); cur = disk_end; printf("%d ", disk_end);
        // jump to 0 (not counted)
        cur = 0;
        for(int i=0;i<nl;i++){ printf("%d ", left[i]); total += absdiff(cur,left[i]); cur = left[i]; }
    }
    printf("\nTotal head movement: %ld\n", total);
}

int main(){
    int req[] = {95,180,34,119,11,123,62,64};
    int n = sizeof(req)/sizeof(req[0]);
    int head = 50, disk_end = 199;
    printf("LOOK:\n"); simulate(req,n,head,disk_end,0);
    printf("\nC-LOOK:\n"); simulate(req,n,head,disk_end,1);
    printf("\nSCAN:\n"); simulate(req,n,head,disk_end,2);
    printf("\nC-SCAN:\n"); simulate(req,n,head,disk_end,3);
    return 0;
}
