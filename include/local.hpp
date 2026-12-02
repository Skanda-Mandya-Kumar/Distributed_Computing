#pragma once
#include "matrix.hpp"
inline Matrix local(const Matrix&a,const Matrix&b,int threads){
 Matrix c(a.rows,b.cols);
 #pragma omp parallel for schedule(static) num_threads(threads)
 for(int i=0;i<a.rows;i++)for(int k=0;k<a.cols;k++){double x=a(i,k);
 #pragma omp simd
 for(int j=0;j<b.cols;j++)c(i,j)+=x*b(k,j);}
 return c;
}
