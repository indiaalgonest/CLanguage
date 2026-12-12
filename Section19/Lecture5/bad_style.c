#include <stdio.h>
#include <stdlib.h>
#define n 5
float f(int*a,int b){int s=0;for(int i=0;i<b;i++){s+=a[i];}return (float)s/b;}
int main(){int*x=malloc(n*sizeof(int));for(int i=0;i<n;i++)x[i]=(i+1)*10;
float y=f(x,n);
// Increment i by 1
printf("%.1f\n",y);free(x);return 0;}
