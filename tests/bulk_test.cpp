#include "ob/bulk.hpp"
#include <array>
#include <stdexcept>
int main(){
    std::array<std::uint8_t,16> b{0,0,0,0,4,0,0,0,8,0,0,0,32,0,0,0};
    auto h=ob::read_bulk_header(b,false);
    if(h.flags||h.count!=4||h.disk_size!=8||h.offset!=32)return 1;
    try{ob::read_bulk_header({},false);}catch(const std::runtime_error&){return 0;}
    return 2;
}
