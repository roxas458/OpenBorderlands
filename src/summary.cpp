#include "ob/summary.hpp"
#include <fstream>
#include <stdexcept>
namespace ob {
PackageSummary read_summary(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open package");
    in.seekg(0, std::ios::end);
    const auto size = in.tellg();
    if (size < 12) throw std::runtime_error("Truncated package");
    in.seekg(0);
    PackageSummary s;
    auto read = [&](unsigned n, bool big) {
        std::uint32_t v = 0;
        for (unsigned i=0;i<n;++i) {
            int b=in.get();
            if (b==EOF) throw std::runtime_error("Truncated header");
            v |= std::uint32_t(b) << (8*(big ? n-1-i : i));
        }
        return v;
    };
    auto magic=read(4,false);
    if (magic==0xc1832a9eU) s.big_endian=true;
    else if (magic!=0x9e2a83c1U) throw std::runtime_error("Unknown package signature");
    auto u32=[&]{return read(4,s.big_endian);};
    s.version=static_cast<std::uint16_t>(read(2,s.big_endian));
    s.licensee_version=static_cast<std::uint16_t>(read(2,s.big_endian));
    s.header_size=u32();
    if (s.header_size<44 || s.header_size>static_cast<std::uint64_t>(static_cast<std::streamoff>(size))) throw std::runtime_error("Unsupported header size");
    auto length=u32();
    if (length>4096 || 44ULL+length>s.header_size) throw std::runtime_error("Unsupported folder encoding or length");
    for (std::uint32_t i=0;i<length;++i) {
        int c=in.get();
        if(c==EOF) throw std::runtime_error("Truncated folder");
        if(i+1==length) {if(c!=0) throw std::runtime_error("Unterminated folder");}
        else s.folder.push_back(static_cast<char>(c));
    }
    s.flags=u32();
    s.name_count=u32(); s.name_offset=u32();
    s.export_count=u32(); s.export_offset=u32();
    s.import_count=u32(); s.import_offset=u32();
    auto validate=[&](std::uint32_t count,std::uint32_t offset){
        if(count>10000000U || (count && (offset<static_cast<std::uint64_t>(static_cast<std::streamoff>(in.tellg())) || offset>=s.header_size))) throw std::runtime_error("Invalid table bounds");
    };
    validate(s.name_count,s.name_offset);
    validate(s.export_count,s.export_offset);
    validate(s.import_count,s.import_offset);
    return s;
}
}
