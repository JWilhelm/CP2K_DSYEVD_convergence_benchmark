/* replay_dsyevd <matrix file>...: diagonalises each saved matrix with dsyevd and dsyev; prints info, residual |AV-VE|, |V^T V-1| */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
void dsyevd_(char*,char*,int*,double*,int*,double*,double*,int*,int*,int*,int*,size_t,size_t);
void dsyev_(char*,char*,int*,double*,int*,double*,double*,int*,int*,size_t,size_t);
#ifdef OPENBLAS
char*openblas_get_config(void);char*openblas_get_corename(void);
#endif
static void quality(long n,double*a,double*v,double*w,double*r,double*o){*r=*o=0;
 for(long k=0;k<n;k++){for(long i=0;i<n;i++){double s=0,t=0;for(long j=0;j<n;j++){s+=a[i+j*n]*v[j+k*n];t+=v[j+i*n]*v[j+k*n];}
  s=fabs(s-w[k]*v[i+k*n]);t=fabs(t-(i==k));if(!(s<=*r))*r=s;if(!(t<=*o))*o=t;}}}
int main(int c,char**f){
#ifdef OPENBLAS
 printf("%s core %s\n",openblas_get_config(),openblas_get_corename());
#endif
 for(int q=1;q<c;q++){long N;FILE*i=fopen(f[q],"rb");if(fread(&N,8,1,i)!=1)return 1;int n=N;double*a=malloc(8*N*N),*v=malloc(8*N*N),*w=malloc(8*N),*w2=malloc(8*N);
  if(fread(a,8,N*N,i)!=N*N)return 1;fclose(i);int lw=2*n*n+6*n+1,li=5*n+3,info;double*wk=malloc(8L*lw);int*iw=malloc(4*li);double r,o;
  memcpy(v,a,8*N*N);dsyevd_("V","U",&n,v,&n,w,wk,&lw,iw,&li,&info,1,1);quality(N,a,v,w,&r,&o);
  printf("%-45s dsyevd info %6d residual %.1e orthogonality %.1e",f[q],info,r,o);
  memcpy(v,a,8*N*N);dsyev_("V","U",&n,v,&n,w2,wk,&lw,&info,1,1);quality(N,a,v,w2,&r,&o);double d=0;for(int k=0;k<n;k++)d=fmax(d,fabs(w[k]-w2[k]));
  printf(" | dsyev info %d residual %.1e orthogonality %.1e eig min %.6e max %.6e |diff| %.1e\n",info,r,o,w2[0],w2[n-1],d);}
}
