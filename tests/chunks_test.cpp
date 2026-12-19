#include "ob/chunks.hpp"
#include <stdexcept>
int main(){
    if(!ob::read_chunked({}, {}, 0, 0).empty()) return 1;
    try{ob::read_chunked({}, {}, 0, 1);}catch(const std::runtime_error&){return 0;}
    return 2;
}
