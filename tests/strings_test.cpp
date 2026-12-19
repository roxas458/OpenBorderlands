#include "ob/strings.hpp"
#include <sstream>
int main(){
    std::istringstream a(std::string("\x02\0\0\0A\0",6));
    if(ob::read_fstring(a,false)!="A") return 1;
    std::istringstream b(std::string("\xfe\xff\xff\xff\x16\x04\0\0",8));
    if(ob::read_fstring(b,false)!="\xd0\x96") return 2;
    std::istringstream c(std::string("\x02\0\0\0A",5));
    try{ob::read_fstring(c,false);}catch(...){return 0;}
    return 3;
}
