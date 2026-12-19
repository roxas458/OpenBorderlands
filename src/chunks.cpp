#include "ob/chunks.hpp"
#include "ob/compressed.hpp"
#include <algorithm>
#include <stdexcept>
#include <limits>
namespace ob {
std::vector<std::uint8_t> read_chunked(const std::filesystem::path& path,std::span<const Chunk> chunks,std::uint64_t offset,std::size_t size){
    constexpr std::uint64_t cap=256ULL*1024*1024;
    if(size>cap||size>std::numeric_limits<std::uint64_t>::max()-offset) throw std::runtime_error("Invalid virtual range");
    std::uint64_t previous=0;
    for(const auto& c:chunks){
        if(!c.logical_size||c.logical_size>cap||!c.physical_size||c.physical_size>cap||c.logical_offset<previous||c.logical_size>std::numeric_limits<std::uint64_t>::max()-c.logical_offset) throw std::runtime_error("Invalid chunk map");
        previous=c.logical_offset+c.logical_size;
    }
    std::vector<std::uint8_t> out;out.reserve(size);
    while(out.size()<size){
        auto pos=offset+out.size();
        auto it=std::find_if(chunks.begin(),chunks.end(),[&](const Chunk& c){return pos>=c.logical_offset&&pos-c.logical_offset<c.logical_size;});
        if(it==chunks.end()) throw std::runtime_error("Unmapped virtual offset");
        auto packed=read_payload(path,it->physical_offset,it->physical_size);
        bool little=packed.size()>=4&&packed[0]==0xc1&&packed[1]==0x83&&packed[2]==0x2a&&packed[3]==0x9e;
        bool big=packed.size()>=4&&packed[0]==0x9e&&packed[1]==0x2a&&packed[2]==0x83&&packed[3]==0xc1;
        auto data=(little||big)?decode_ue3_zlib(packed,big):inflate_payload(packed,static_cast<std::size_t>(it->logical_size));
        if(data.size()!=it->logical_size) throw std::runtime_error("Chunk logical size mismatch");
        auto start=static_cast<std::size_t>(pos-it->logical_offset);
        auto n=std::min(size-out.size(),data.size()-start);
        out.insert(out.end(),data.begin()+start,data.begin()+start+n);
    }
    return out;
}
}
