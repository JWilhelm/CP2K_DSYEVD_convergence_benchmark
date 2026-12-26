/* LD_PRELOAD wrapper of LAPACK dsyevd: saves the input matrix of every call that returns info /= 0 (all calls if DSYEVD_SAVE_ALL is set)
   and prints whether that matrix is finite and symmetric. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
typedef void (*dsyevd_t)(char*,char*,int*,double*,int*,double*,double*,int*,int*,int*,int*,size_t,size_t);
static int ncall=0;
void dsyevd_(char*j,char*u,int*n,double*a,int*lda,double*w,double*work,int*lw,int*iw,int*liw,int*info,size_t l1,size_t l2){
  static dsyevd_t real; if(!real) real=(dsyevd_t)dlsym(RTLD_NEXT,"dsyevd_");
  long N=*n; double*c=NULL; int id=__sync_add_and_fetch(&ncall,1);
  if(*lw!=-1){c=malloc(N*N*8+8);for(long k=0;k<N;k++)memcpy(c+k*N,a+k*(long)*lda,N*8);}
  real(j,u,n,a,lda,w,work,lw,iw,liw,info,l1,l2);
  if(c&&(*info||getenv("DSYEVD_SAVE_ALL"))){
    long bad=0;double as=0,mx=0;
    for(long k=0;k<N;k++)for(long i=0;i<N;i++){double x=c[i+k*N];if(!isfinite(x))bad++;if(fabs(x)>mx)mx=fabs(x);double d=fabs(x-c[k+i*N]);if(d>as)as=d;}
    char f[200],h[64];gethostname(h,64);const char*r=getenv("OMPI_COMM_WORLD_RANK");
    snprintf(f,200,"dsyevd_rank%s_call%d_n%ld_info%d.bin",r?r:"0",id,N,*info);
    FILE*o=fopen(f,"wb");fwrite(&N,8,1,o);fwrite(c,8,N*N,o);fclose(o);
    fprintf(stderr,"DSYEVD rank %s call %d n %ld info %d not_finite %ld max|a| %.6e max|a-aT| %.3e host %s\n",r?r:"0",id,N,*info,bad,mx,as,h);
  }
  free(c);
}
