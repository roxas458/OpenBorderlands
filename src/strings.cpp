#include "ob/strings.hpp"
#include <stdexcept>
namespace ob {
static unsigned byte(std::istream& in) {
    int c=in.get(); if(c<0) throw std::runtime_error("Unexpected EOF"); return static_cast<unsigned>(c);
}
std::uint32_t read_u32(std::istream& in,bool big){
    std::uint32_t v=0;
    for(unsigned i=0;i<4;++i) v|=std::uint32_t(byte(in))<<(8*(big?3-i:i));
    return v;
}
static void utf8(std::string& out,unsigned c){
    if(c<128) out+=char(c);
    else if(c<2048){out+=char(192|(c>>6));out+=char(128|(c&63));}
    else if(c<65536){out+=char(224|(c>>12));out+=char(128|((c>>6)&63));out+=char(128|(c&63));}
    else {out+=char(240|(c>>18));out+=char(128|((c>>12)&63));out+=char(128|((c>>6)&63));out+=char(128|(c&63));}
}
std::string read_fstring(std::istream& in,bool big){
    auto raw=read_u32(in,big);
    bool wide=(raw&0x80000000U)!=0;
    auto n=wide?0U-raw:raw;
    if(n>1048576) throw std::runtime_error("String too long");
    std::string out;
    auto unit=[&](){auto a=byte(in),b=byte(in);return big?(a<<8)|b:(b<<8)|a;};
    for(unsigned i=0;i<n;++i){
        unsigned c=wide?unit():byte(in);
        if(i+1==n){if(c) throw std::runtime_error("Missing terminator");break;}
        if(wide && c>=0xd800 && c<=0xdbff){
            if(i+2>=n) throw std::runtime_error("Truncated surrogate");
            auto low=unit();++i;
            if(low<0xdc00||low>0xdfff) throw std::runtime_error("Invalid surrogate");
            c=0x10000+((c-0xd800)<<10)+(low-0xdc00);
        } else if(wide && c>=0xdc00 && c<=0xdfff) throw std::runtime_error("Invalid surrogate");
        if(wide) utf8(out,c); else out+=char(c);
    }
    return out;
}
}
