#include "ob/summary.hpp"
#include <iostream>
#include <exception>
int main(int argc,char** argv){
    std::cout<<"OpenBorderlands 0.2.0\n";
    if(argc!=2){std::cout<<"Usage: OpenBorderlands <package-file>\n";return argc==1?0:2;}
    try {
        auto s=ob::read_summary(argv[1]);
        std::cout<<"Version: "<<s.version<<" / "<<s.licensee_version<<"\nHeader: "<<s.header_size<<"\nNames: "<<s.name_count<<" @ "<<s.name_offset<<"\nImports: "<<s.import_count<<" @ "<<s.import_offset<<"\nExports: "<<s.export_count<<" @ "<<s.export_offset<<"\n";
        return 0;
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
