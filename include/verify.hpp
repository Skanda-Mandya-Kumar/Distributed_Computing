#pragma once
#include "matrix.hpp"
#include <cmath>
#include <algorithm>
#include <stdexcept>
inline double validate(const Matrix&a,const Matrix&b,const Matrix&c){
 double worst=0;std::size_t stride=std::max<std::size_t>(1,c.data.size()/1024);
 for(std::size_t x=0;x<c.data.size();x+=stride){int i=x/c.cols,j=x%c.cols;double s=0;for(int k=0;k<a.cols;k++)s+=a(i,k)*b(k,j);double e=std::abs(s-c.data[x]);if(!std::isfinite(e)||e>1e-9*(1+std::abs(s)))throw std::runtime_error("verification failed");worst=std::max(worst,e);}
 return worst;
}
