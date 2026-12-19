#include "ob/payload.hpp"
#include <stdexcept>
int main(){
    try {ob::inflate_payload({},0);} catch(const std::runtime_error&){return 0;}
    return 1;
}
