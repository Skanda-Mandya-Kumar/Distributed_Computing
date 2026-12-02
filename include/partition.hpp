#pragma once
#include <vector>
struct Partition{
 std::vector<int> rows,offset;
 Partition(int m,int p):rows(p),offset(p){int pos=0;for(int r=0;r<p;r++){rows[r]=m/p+(r<m%p);offset[r]=pos;pos+=rows[r];}}
 std::vector<int> counts(int width)const{auto v=rows;for(auto&x:v)x*=width;return v;}
 std::vector<int> displs(int width)const{auto v=offset;for(auto&x:v)x*=width;return v;}
};
