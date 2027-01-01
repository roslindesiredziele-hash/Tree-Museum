#include "Benchmark.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <sys/types.h>
#include <sys/sysctl.h>
#endif
namespace {
double quantile(const std::vector<double>& v,double p){double x=p*(v.size()-1);auto a=static_cast<std::size_t>(x),b=std::min(a+1,v.size()-1);return v[a]+(v[b]-v[a])*(x-a);}
struct Summary{double median,q1,q3,iqr;};
Summary stats(std::vector<double> v){std::sort(v.begin(),v.end());double a=quantile(v,.25),b=quantile(v,.75);return{quantile(v,.5),a,b,b-a};}
std::string cpu(){
#if defined(_WIN32)
const char* p=std::getenv("PROCESSOR_IDENTIFIER");return p?p:"unknown";
#elif defined(__linux__)
std::ifstream f("/proc/cpuinfo");std::string s;while(std::getline(f,s))if(s.rfind("model name",0)==0){auto p=s.find(':');return p==std::string::npos?"unknown":s.substr(p+2);}return "unknown";
#elif defined(__APPLE__)
char s[256]{};size_t n=sizeof(s);return sysctlbyname("machdep.cpu.brand_string",s,&n,nullptr,0)==0?s:"unknown";
#else
return "unknown";
#endif
}
#if defined(_WIN32)
const char* os="Windows";
#elif defined(__APPLE__)
const char* os="macOS";
#elif defined(__linux__)
const char* os="Linux";
#else
const char* os="unknown";
#endif
#if defined(__clang__)
const std::string compiler=std::string("Clang ")+__clang_version__;
#elif defined(__GNUC__)
const std::string compiler=std::string("GCC ")+__VERSION__;
#elif defined(_MSC_VER)
const std::string compiler="MSVC "+std::to_string(_MSC_VER);
#else
const std::string compiler="unknown";
#endif
}
int main(){
constexpr int runs=20;std::vector<int> sizes{127,255,511,1023,2047,4095,8191,16383};
std::ofstream f("data/benchmark.csv");if(!f){std::cerr<<"Cannot open data/benchmark.csv\n";return 1;}
f<<"OS,Compiler,Build,CompilerFlags,CPUModel,LogicalThreads,Seed,Size,Operation,MedianMs,Q1Ms,Q3Ms,IQRMs\n";
for(int n:sizes){int h=0;
std::vector<std::pair<std::string,std::function<double()>>> ops{
{"BST_random_insert",[&]{return BenchmarkRandomBST(n,h);}},
{"BST_balanced_insert",[&]{return BenchmarkBalancedBST(n,h);}},
{"std_set_insert",[&]{return BenchmarkStdSet(n);}},
{"BST_delete",[&]{return BenchmarkDeleteBST(n);}},
{"AVL_insert",[&]{return BenchmarkAVL(n,h);}},
{"AVL_delete",[&]{return BenchmarkDeleteAVL(n);}},
{"std_set_delete",[&]{return BenchmarkDeleteStdSet(n);}},
{"BST_search",[&]{return AverageSearchBST(n,1);}},
{"AVL_search",[&]{return AverageSearchAVL(n,1);}},
{"ternary_search",[&]{return AverageSearchTernary(n,1);}},
{"std_set_search",[&]{return AverageSearchStdSet(n,1);}}};
std::vector<std::vector<double>> samples(ops.size());
for(int r=0;r<runs;++r)for(std::size_t k=0;k<ops.size();++k){auto i=(k+static_cast<std::size_t>(r))%ops.size();samples[i].push_back(ops[i].second());}
for(std::size_t i=0;i<ops.size();++i){auto s=stats(samples[i]);f<<'"'<<os<<"\",\""<<compiler<<"\",\""<<TREE_BUILD_TYPE<<"\",\""<<TREE_CXX_FLAGS<<"\",\""<<cpu()<<"\","<<std::thread::hardware_concurrency()<<','<<kBenchmarkSeed<<','<<n<<','<<ops[i].first<<','<<std::setprecision(10)<<s.median<<','<<s.q1<<','<<s.q3<<','<<s.iqr<<'\n';}
std::cout<<"Completed "<<n<<" elements with interleaved samples.\n";
}return 0;}
