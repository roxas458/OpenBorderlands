#include "ob/summary.hpp"
#include "ob/tables.hpp"
#include "ob/index.hpp"
#include <string_view>
#include <iostream>
#include <exception>
int main(int argc,char** argv){
    std::cout<<"OpenBorderlands 0.3.4\n";
    if(argc==3 && std::string_view(argv[1])=="--index"){try{for(const auto& p:ob::index_packages(argv[2])) std::cout<<p.string()<<'\n';return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
    if(argc!=2){std::cout<<"Usage: OpenBorderlands <package-file>\n";return argc==1?0:2;}
    try {
        auto s=ob::read_summary(argv[1]);
        auto tables=ob::read_tables(argv[1],s);
        std::cout<<"Decoded names: "<<tables.names.size()<<"\nDecoded imports: "<<tables.imports.size()<<'\n';
        std::cout<<"Version: "<<s.version<<" / "<<s.licensee_version<<"\nHeader: "<<s.header_size<<"\nNames: "<<s.name_count<<" @ "<<s.name_offset<<"\nImports: "<<s.import_count<<" @ "<<s.import_offset<<"\nExports: "<<s.export_count<<" @ "<<s.export_offset<<"\n";
        return 0;
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
