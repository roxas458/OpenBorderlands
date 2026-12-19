#include "ob/tables.hpp"
#include "ob/strings.hpp"
#include <fstream>
#include <stdexcept>
#include <bit>
namespace ob {
PackageTables read_tables(const std::filesystem::path& path,const PackageSummary& s){
    std::ifstream in(path,std::ios::binary);
    if(!in) throw std::runtime_error("Cannot open package");
    PackageTables t;
    auto u=[&]{return read_u32(in,s.big_endian);};
    auto ref=[&]{return NameRef{u(),u()};};
    auto bound=[&](std::uint32_t start){
        auto end=s.header_size;
        for(auto x:{s.name_offset,s.import_offset,s.export_offset}) if(x>start && x<end) end=x;
        return end;
    };
    auto check=[&](std::uint32_t end){auto p=in.tellg();if(p<0||static_cast<std::uint64_t>(static_cast<std::streamoff>(p))>end) throw std::runtime_error("Table exceeds bounds");};
    if(s.name_count){
        auto end=bound(s.name_offset);
        if(s.name_offset>=end||s.name_count>(end-s.name_offset)/12) throw std::runtime_error("Invalid name table");
        in.seekg(s.name_offset);
        for(std::uint32_t i=0;i<s.name_count;++i){
            auto name=read_fstring(in,s.big_endian);u();u();check(end);
            t.names.push_back(std::move(name));
        }
    }
    if(s.import_count){
        auto end=bound(s.import_offset);
        if(s.import_offset>=end||s.import_count>(end-s.import_offset)/28) throw std::runtime_error("Invalid import table");
        in.seekg(s.import_offset);
        for(std::uint32_t i=0;i<s.import_count;++i){
            Import entry;entry.class_package=ref();entry.class_name=ref();entry.outer=std::bit_cast<std::int32_t>(u());entry.object_name=ref();check(end);
            resolve_name(t,entry.class_package);resolve_name(t,entry.class_name);resolve_name(t,entry.object_name);
            if(entry.outer<0 && -static_cast<std::int64_t>(entry.outer)>s.import_count) throw std::runtime_error("Invalid outer import");
            if(entry.outer>0 && static_cast<std::uint32_t>(entry.outer)>s.export_count) throw std::runtime_error("Invalid outer export");
            t.imports.push_back(entry);
        }
    }
    return t;
}
std::string resolve_name(const PackageTables& t,NameRef r){
    if(r.index>=t.names.size()) throw std::runtime_error("Invalid name reference");
    auto name=t.names[r.index];if(r.number) name+="_"+std::to_string(r.number-1);return name;
}
}
