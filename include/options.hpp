#pragma once
#include <string>
#include <stdexcept>
#include <climits>
struct Options{
 std::string mode;int m,n,k,threads,tile;
 Options(int argc,char**argv){if(argc!=7)throw std::runtime_error("usage: gemm serial|omp|mpi|hybrid M N K threads tile");
 mode=argv[1];m=std::stoi(argv[2]);n=std::stoi(argv[3]);k=std::stoi(argv[4]);threads=std::stoi(argv[5]);tile=std::stoi(argv[6]);
 if(m<=0||n<=0||k<=0||threads<=0||tile<=0||tile>1000000||m>1000000||n>1000000||k>1000000||1LL*m*n>INT_MAX||1LL*m*k>INT_MAX||1LL*k*n>INT_MAX)throw std::runtime_error("invalid dimensions or MPI count overflow");
 if(mode!="serial"&&mode!="omp"&&mode!="mpi"&&mode!="hybrid")throw std::runtime_error("unknown mode");
 }
};
