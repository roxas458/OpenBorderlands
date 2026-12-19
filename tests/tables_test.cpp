#include "ob/tables.hpp"
#include <stdexcept>
int main(){
    ob::PackageTables t;t.names={"None","Texture"};
    if(ob::resolve_name(t,{1,0})!="Texture") return 1;
    if(ob::resolve_name(t,{1,2})!="Texture_1") return 2;
    try{ob::resolve_name(t,{2,0});}catch(const std::runtime_error&){return 0;}
    return 3;
}
