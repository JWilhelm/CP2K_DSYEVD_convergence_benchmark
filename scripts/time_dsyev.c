/* LD_PRELOAD wrapper: number of calls, largest matrix and total time of dsyev and dsyevd per MPI rank, printed at the end;
   every dsyevd that returns info /= 0 is reported */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static double t[2]; static int calls[2], nmax[2];
static double now(void){struct timespec s; clock_gettime(CLOCK_MONOTONIC,&s); return s.tv_sec+1e-9*s.tv_nsec;}
static void add(int k,int n,double d){
#pragma omp critical
  {t[k]+=d; calls[k]++; if(n>nmax[k]) nmax[k]=n;}}
void dsyev_(char*j,char*u,int*n,double*a,int*lda,double*w,double*work,int*lw,int*info,size_t l1,size_t l2){
  static void(*real)(char*,char*,int*,double*,int*,double*,double*,int*,int*,size_t,size_t); if(!real) real=dlsym(RTLD_NEXT,"dsyev_");
  double s=now(); real(j,u,n,a,lda,w,work,lw,info,l1,l2); add(0,*n,now()-s);}
void dsyevd_(char*j,char*u,int*n,double*a,int*lda,double*w,double*work,int*lw,int*iw,int*liw,int*info,size_t l1,size_t l2){
  static void(*real)(char*,char*,int*,double*,int*,double*,double*,int*,int*,int*,int*,size_t,size_t); if(!real) real=dlsym(RTLD_NEXT,"dsyevd_");
  double s=now(); real(j,u,n,a,lda,w,work,lw,iw,liw,info,l1,l2); add(1,*n,now()-s);
  if(*info) fprintf(stderr,"DSYEVD rank %s n %d info %d\n",getenv("OMPI_COMM_WORLD_RANK"),*n,*info);}
__attribute__((destructor)) static void report(void){ if(calls[0]+calls[1])
  fprintf(stderr,"TIME rank %s dsyev calls %d largest %d %.3f s | dsyevd calls %d largest %d %.3f s\n",getenv("OMPI_COMM_WORLD_RANK"),calls[0],nmax[0],t[0],calls[1],nmax[1],t[1]);}
