#include "ob/compressed.hpp"
#include <stdexcept>
#include <algorithm>
namespace ob {
std::vector<std::uint8_t> decode_ue3_zlib(std::span<const std::uint8_t> bytes,bool big){
    std::size_t pos=0;
    auto u=[&](){
        if(bytes.size()-pos<4) throw std::runtime_error("Truncated compressed header");
        std::uint32_t v=0;
        for(unsigned i=0;i<4;++i) v|=std::uint32_t(bytes[pos++])<<(8*(big?3-i:i));
        return v;
    };
    constexpr std::uint32_t cap=256U*1024*1024;
    if(u()!=0x9e2a83c1U) throw std::runtime_error("Invalid compressed tag");
    auto block=u(),packed=u(),plain=u();
    if(!block||block>cap||!plain||plain>cap||packed>cap) throw std::runtime_error("Invalid compressed sizes");
    auto count=(std::uint64_t(plain)+block-1)/block;
    if(count>(bytes.size()-pos)/8||count>1048576) throw std::runtime_error("Invalid block count");
    std::vector<std::pair<std::uint32_t,std::uint32_t>> sizes;
    std::uint64_t p=0,q=0;
    for(std::uint64_t i=0;i<count;++i){
        auto a=u(),b=u();
        if(!a||b!=std::min<std::uint64_t>(block,plain-q)) throw std::runtime_error("Invalid block size");
        p+=a;q+=b;sizes.emplace_back(a,b);
    }
    if(p!=packed||q!=plain||p!=bytes.size()-pos) throw std::runtime_error("Compressed totals mismatch");
    std::vector<std::uint8_t> out;out.reserve(plain);
    for(auto [a,b]:sizes){
        auto data=inflate_payload(bytes.subspan(pos,a),b);
        out.insert(out.end(),data.begin(),data.end());pos+=a;
    }
    return out;
}
}
