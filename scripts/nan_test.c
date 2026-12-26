#include <math.h>
#include <stdio.h>
#include <stdlib.h>
void dsyevd_(char*,char*,int*,double*,int*,double*,double*,int*,int*,int*,int*,size_t,size_t);
void dsyev_(char*,char*,int*,double*,int*,double*,double*,int*,int*,size_t,size_t);
int main(){int s[]={5,29,70,212};for(int q=0;q<4;q++)for(int kind=0;kind<3;kind++){int n=s[q],info,i2;double*a=calloc(n*n,8),*b=calloc(n*n,8),*w=calloc(n,8);
 for(int i=0;i<n*n;i++)a[i]=b[i]=kind==1?NAN:1./(1+i%n+i/n);if(kind==0)a[n+0]=b[n+0]=NAN;if(kind==2)a[n+0]=b[n+0]=INFINITY;
 int lw=2*n*n+6*n+1,li=5*n+3;double*wk=malloc(8L*lw);int*iw=malloc(4*li);
 dsyevd_("V","U",&n,a,&n,w,wk,&lw,iw,&li,&info,1,1);double w1=w[0];dsyev_("V","U",&n,b,&n,w,wk,&lw,&i2,1,1);
 printf("n %d %s dsyevd info %d w %g | dsyev info %d w %g\n",n,kind==0?"one NaN":kind==1?"all NaN":"one Inf",info,w1,i2,w[0]);}}
