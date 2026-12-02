#pragma once
#include <vector>
#include <cstddef>
struct Matrix {
 int rows,cols;std::vector<double> data;
 Matrix(int r,int c):rows(r),cols(c),data(std::size_t(r)*c,0){}
 double& operator()(int i,int j){return data[std::size_t(i)*cols+j];}
 double operator()(int i,int j)const{return data[std::size_t(i)*cols+j];}
};
