/* failure_rate <matrix file>...: diagonalises each saved matrix 10000 times with dsyevd, every element changed by a random relative
   rounding error of up to 1e-15 (symmetric); counts info /= 0. For every failure dsyev solves the same matrix (count of failures, largest residual). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void dsyevd_(char*,char*,int*,double*,int*,double*,double*,int*,int*,int*,int*,size_t,size_t);
void dsyev_(char*,char*,int*,double*,int*,double*,double*,int*,int*,size_t,size_t);
int main(int c,char**f){for(int q=1;q<c;q++){long N;FILE*i=fopen(f[q],"rb");if(!i||fread(&N,8,1,i)!=1)return 1;int n=N,info;int nt=n>100?300:10000;
 double*a=malloc(8*N*N),*p=malloc(8*N*N),*v=malloc(8*N*N),*w=malloc(8*N);if(fread(a,8,N*N,i)!=N*N)return 1;fclose(i);
 int lw=2*n*n+6*n+1,li=5*n+3;double*wk=malloc(8L*lw);int*iw=malloc(4*li);srand48(1);int bad=0,bad2=0;double rm=0;
 for(int t=0;t<nt;t++){for(long k=0;k<N;k++)for(long j=0;j<=k;j++)p[j+k*N]=p[k+j*N]=a[j+k*N]*(1+1e-15*(2*drand48()-1));
  memcpy(v,p,8*N*N);dsyevd_("V","U",&n,v,&n,w,wk,&lw,iw,&li,&info,1,1);
  if(info){bad++;memcpy(v,p,8*N*N);dsyev_("V","U",&n,v,&n,w,wk,&lw,&info,1,1);if(info)bad2++;
   for(long k=0;k<N;k++)for(long l=0;l<N;l++){double s=0;for(long j=0;j<N;j++)s+=p[l+j*N]*v[j+k*N];s=fabs(s-w[k]*v[l+k*N])/fabs(w[N-1]);if(!(s<=rm))rm=s;}}}
 printf("%-46s n %4d dsyevd failed %5d of %d, dsyev failed %d of these, largest relative residual %.1e\n",f[q],n,bad,nt,bad2,rm);}}
