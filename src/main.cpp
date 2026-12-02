#include <mpi.h>
#include <omp.h>
#include <iostream>
#include <iomanip>
#include "options.hpp"
#include "input.hpp"
#include "serial.hpp"
#include "local.hpp"
#include "blocked.hpp"
#include "partition.hpp"
#include "verify.hpp"
int main(int argc,char**argv){
 int provided;MPI_Init_thread(&argc,&argv,MPI_THREAD_FUNNELED,&provided);
 int rank,p;MPI_Comm_rank(MPI_COMM_WORLD,&rank);MPI_Comm_size(MPI_COMM_WORLD,&p);
 try{
 if(provided<MPI_THREAD_FUNNELED)throw std::runtime_error("MPI thread support insufficient");
 Options o(argc,argv);if((o.mode=="serial"||o.mode=="omp")&&p!=1)throw std::runtime_error("local modes require one rank");
 int threads=(o.mode=="serial"||o.mode=="mpi")?1:o.threads;
 omp_set_dynamic(0);
 Partition part(o.m,p);auto ac=part.counts(o.k),ad=part.displs(o.k),cc=part.counts(o.n),cd=part.displs(o.n);
 Matrix a(rank==0?o.m:0,o.k),b(o.k,o.n),c(rank==0?o.m:0,o.n),la(part.rows[rank],o.k);
 if(rank==0){fill(a,7);fill(b,11);}
 MPI_Barrier(MPI_COMM_WORLD);double start=MPI_Wtime();
 if(o.mode=="serial"||o.mode=="omp"){
 double t=MPI_Wtime();c=o.mode=="serial"?serial(a,b):blocked(a,b,threads,o.tile);double compute=MPI_Wtime()-t;
 double total=MPI_Wtime()-start;double err=validate(a,b,c);
 std::cout<<std::setprecision(10)<<o.mode<<","<<o.m<<","<<o.n<<","<<o.k<<","<<p<<","<<threads<<","<<o.tile<<","<<total<<","<<compute<<",0,"<<2.0*o.m*o.n*o.k/total/1e9<<","<<err<<"\n";
 }else{
 double t=MPI_Wtime();
 MPI_Scatterv(a.data.data(),ac.data(),ad.data(),MPI_DOUBLE,la.data.data(),ac[rank],MPI_DOUBLE,0,MPI_COMM_WORLD);
 MPI_Bcast(b.data.data(),o.k*o.n,MPI_DOUBLE,0,MPI_COMM_WORLD);
 double comm=MPI_Wtime()-t;t=MPI_Wtime();
 Matrix lc=blocked(la,b,threads,o.tile);
 double compute=MPI_Wtime()-t;t=MPI_Wtime();
 MPI_Gatherv(lc.data.data(),cc[rank],MPI_DOUBLE,c.data.data(),cc.data(),cd.data(),MPI_DOUBLE,0,MPI_COMM_WORLD);
 comm+=MPI_Wtime()-t;double total=MPI_Wtime()-start;
 double vals[3]={total,compute,comm},maxima[3];MPI_Reduce(vals,maxima,3,MPI_DOUBLE,MPI_MAX,0,MPI_COMM_WORLD);
 if(rank==0){double err=validate(a,b,c);std::cout<<std::setprecision(10)<<o.mode<<","<<o.m<<","<<o.n<<","<<o.k<<","<<p<<","<<threads<<","<<o.tile<<","<<maxima[0]<<","<<maxima[1]<<","<<maxima[2]<<","<<2.0*o.m*o.n*o.k/maxima[0]/1e9<<","<<err<<"\n";}
 }
 }catch(const std::exception&e){std::cerr<<"rank "<<rank<<": "<<e.what()<<"\n";MPI_Abort(MPI_COMM_WORLD,1);return 1;}
 MPI_Finalize();return 0;
}
