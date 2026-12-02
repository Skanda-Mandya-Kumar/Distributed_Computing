#pragma once
#include "matrix.hpp"
inline void fill(Matrix& a,int seed){for(int i=0;i<a.rows;i++)for(int j=0;j<a.cols;j++)a(i,j)=((17LL*i+13LL*j+seed)%31-15)/16.0;}
