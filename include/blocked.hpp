#pragma once
#include "matrix.hpp"
#include <algorithm>
inline Matrix blocked(const Matrix&a,const Matrix&b,int threads,int tile){
 Matrix c(a.rows,b.cols);
 #pragma omp parallel for schedule(static) num_threads(threads)
 for(int ii=0;ii<a.rows;ii+=tile)
 for(int kk=0;kk<a.cols;kk+=tile)
 for(int jj=0;jj<b.cols;jj+=tile)
 for(int i=ii;i<std::min(ii+tile,a.rows);i++)
 for(int k=kk;k<std::min(kk+tile,a.cols);k++){
 double x=a(i,k);
 #pragma omp simd
 for(int j=jj;j<std::min(jj+tile,b.cols);j++)c(i,j)+=x*b(k,j);
 }
 return c;
}
