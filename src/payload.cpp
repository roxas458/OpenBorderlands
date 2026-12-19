#include "ob/payload.hpp"
#include <fstream>
#include <stdexcept>
#ifdef OB_HAS_ZLIB
#include <zlib.h>
#endif
namespace ob {
constexpr std::uint64_t limit=256ULL*1024*1024;
std::vector<std::uint8_t> read_payload(const std::filesystem::path& path,std::uint64_t offset,std::uint64_t size){
    std::ifstream in(path,std::ios::binary|std::ios::ate);
    if(!in) throw std::runtime_error("Cannot open payload");
    auto end=in.tellg();
    if(end<0||size>limit||offset>static_cast<std::uint64_t>(static_cast<std::streamoff>(end))||size>static_cast<std::uint64_t>(static_cast<std::streamoff>(end))-offset) throw std::runtime_error("Invalid payload range");
    std::vector<std::uint8_t> data(static_cast<std::size_t>(size));
    in.seekg(static_cast<std::streamoff>(offset));
    if(size&&!in.read(reinterpret_cast<char*>(data.data()),static_cast<std::streamsize>(size))) throw std::runtime_error("Truncated payload");
    return data;
}
std::vector<std::uint8_t> inflate_payload(std::span<const std::uint8_t> input,std::size_t expected){
    if(!expected||expected>limit||input.size()>limit) throw std::runtime_error("Invalid compression size");
#ifdef OB_HAS_ZLIB
    std::vector<std::uint8_t> out(expected);
    uLongf n=static_cast<uLongf>(expected);
    if(uncompress(out.data(),&n,input.data(),static_cast<uLong>(input.size()))!=Z_OK||n!=expected) throw std::runtime_error("Invalid zlib stream");
    return out;
#else
    throw std::runtime_error("Zlib support not compiled");
#endif
}
}
