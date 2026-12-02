#pragma once
#include "matrix.hpp"
inline Matrix serial(const Matrix&a,const Matrix&b){
 Matrix c(a.rows,b.cols);
 for(int i=0;i<a.rows;i++)for(int j=0;j<b.cols;j++)for(int k=0;k<a.cols;k++)c(i,j)+=a(i,k)*b(k,j);
 return c;
}
