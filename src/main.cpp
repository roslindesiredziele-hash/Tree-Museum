#include "Benchmark.h"
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
int main() {
 std::vector<int> sizes{127,255,511,1023,2047,4095,8191,16383};
 constexpr int runs=20;
 std::ofstream file("data/benchmark.csv");
 if(!file){std::cerr<<"Failed to open data/benchmark.csv\n";return 1;}
#if defined(_WIN32)
 const char* os="Windows";
#elif defined(__APPLE__)
 const char* os="macOS";
#elif defined(__linux__)
 const char* os="Linux";
#else
 const char* os="Unknown";
#endif
#if defined(__clang__)
 const std::string compiler=std::string("Clang ")+__clang_version__;
#elif defined(__GNUC__)
 const std::string compiler=std::string("GCC ")+__VERSION__;
#elif defined(_MSC_VER)
 const std::string compiler="MSVC "+std::to_string(_MSC_VER);
#else
 const std::string compiler="Unknown";
#endif
 file<<"OS,Compiler,Build,CPUThreads,Seed,Size,BSTRandomMs,BSTBalancedMs,AVLMs,TernaryRandomMs,TernaryBalancedMs,StdSetMs,BSTDeleteMs,AVLDeleteMs,StdSetDeleteMs,BSTRandomHeight,BSTBalancedHeight,AVLHeight,TernaryRandomHeight,TernaryBalancedHeight,BSTSearchMs,AVLSearchMs,TernarySearchMs,StdSetSearchMs\n";
 for(int size:sizes){
  int rh=0,bh=0,ah=0,th=0,bth=0;
  const double rt=AverageRandomBST(size,runs,rh),bt=AverageBalancedBST(size,runs,bh),st=AverageStdSet(size,runs);
  const double db=AverageDeleteBST(size,runs),ds=AverageDeleteStdSet(size,runs);
  const double at=AverageAVL(size,runs,ah),da=AverageDeleteAVL(size,runs);
  const double tt=AverageTernary(size,runs,th),btt=AverageBalancedTernary(size,runs,bth);
  const double sb=AverageSearchBST(size,runs),sa=AverageSearchAVL(size,runs),stt=AverageSearchTernary(size,runs),ss=AverageSearchStdSet(size,runs);
  file<<os<<",\""<<compiler<<"\",Release,"<<std::thread::hardware_concurrency()<<","<<kBenchmarkSeed<<","<<size<<","<<rt<<","<<bt<<","<<at<<","<<tt<<","<<btt<<","<<st<<","<<db<<","<<da<<","<<ds<<","<<rh<<","<<bh<<","<<ah<<","<<th<<","<<bth<<","<<sb<<","<<sa<<","<<stt<<","<<ss<<"\n";
  std::cout<<"size "<<size<<" | BST search "<<sb<<" ms | AVL search "<<sa<<" ms | ternary search "<<stt<<" ms | std::set search "<<ss<<" ms\n";
 }
 std::cout<<"Benchmark complete. Results saved to data/benchmark.csv\n";
 return 0;
}
