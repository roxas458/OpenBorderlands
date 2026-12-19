#include "ob/bulk.hpp"
#include <stdexcept>
namespace ob {
BulkHeader read_bulk_header(std::span<const std::uint8_t> bytes,bool big){
    if(bytes.size()<16) throw std::runtime_error("Truncated bulk header");
    unsigned pos=0;
    auto u=[&](){std::uint32_t v=0;for(unsigned i=0;i<4;++i)v|=std::uint32_t(bytes[pos++])<<(8*(big?3-i:i));return v;};
    return {u(),u(),u(),u()};
}
std::vector<std::uint8_t> read_uncompressed_bulk(const std::filesystem::path& path,BulkHeader h){
    if(h.flags!=0) throw std::runtime_error("Unsupported bulk flags");
    return read_payload(path,h.offset,h.disk_size);
}
}
