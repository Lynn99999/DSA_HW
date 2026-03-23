#include <stdio.h>
#include <math.h>

long long h[1000000];
long long sum[1000000];
long long stones[1000000];

void sumUp(int n){
    sum[0] = 0;
    for(int i=1; i<=n; i++){
        sum[i] = h[i] + sum[i-1];
    }
}

long long getSum(int L, int R){ //To calculate sigma h[i] from L to R 
    if(L == 0)
    return sum[R];
    else
    return sum[R] - sum[L-1];    
}

int min_m(int L, int R){  //To retun index which has min difference
    long long sigma = getSum(L,R);
    long long length = R-L+1;
    float avg = (float) sigma/length;

    int min = L;
    float difference1 = fabs(avg - h[L]);
    for(int i=L; i<=R; i++){
        float difference2 = fabs(avg-h[i]);
        if(difference2 < difference1){
            min = i;
            difference1 = difference2;
        }
    }
    return min;
}

void type1(int L, int R, long long M){
    int m = min_m(L,R);
    stones[m] = stones[m] + M;   //{1,2,3}   put 10 stones at 3
}                                //{0,0,10}

void type2(long long H, long long M, int n){
     for(int i=1; i<=n; i++){
        if(h[i] == H)
        stones[i] = stones[i] + M;
     }
}

void type3(int S){
    long long total = stones[S];
    printf("%lld\n", total);
    stones[S] = 0;
}

void type4(long long H, int n){
       long long total = 0;
    for(int i=1; i<=n; i++){
        if(h[i] == H){
        total = total + stones[i];
        stones[i] = 0;
        }
    }
    printf("%lld\n", total);
}

int main(){
    int n, T;
    scanf("%d %d", &n, &T);
    for(int i=1; i<=n; i++){
        scanf("%lld", &h[i]);
    }
    sumUp(n); 

    while(T--){
        int type;
        scanf("%d", &type);

        switch(type){
            case 1:{
                int L,R;
                long long M;
                scanf("%d %d %lld", &L, &R, &M);
                type1(L,R,M);
                break;
            }

            case 2:{
                long long H,M;
                scanf("%lld %lld", &H, &M);
                type2(H,M,n);
                break;
            }

            case 3:{
                int S;
                scanf("%d", &S);
                type3(S);
                break;
            }

            case 4:{
                long long H;
                scanf("%lld", &H);
                type4(H,n);
                break;
            }
        }
    }
}








