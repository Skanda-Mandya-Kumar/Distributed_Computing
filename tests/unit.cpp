#include "serial.hpp"
#include "local.hpp"
#include "blocked.hpp"
#include "partition.hpp"
#include "input.hpp"
#include <iostream>
int main(){Matrix a(7,5),b(5,9);fill(a,7);fill(b,11);auto ref=serial(a,b);
 for(int t:{1,2,4})for(int tile:{1,3,16})if(blocked(a,b,t,tile).data!=ref.data)return 1;
 if(local(a,b,2).data!=ref.data)return 2;
 Partition p(7,3);if(p.rows!=std::vector<int>{3,2,2}||p.offset!=std::vector<int>{0,3,5})return 3;
 Partition q(2,4);if(q.rows!=std::vector<int>{1,1,0,0})return 4;
 std::cout<<"PASS\n";
}
