#include "ob/compressed.hpp"
#include <stdexcept>
int main(){
    try{ob::decode_ue3_zlib({},false);}catch(const std::runtime_error&){return 0;}
    return 1;
}
