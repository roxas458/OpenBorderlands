#include "ob/index.hpp"
#include <algorithm>
#include <cctype>
namespace ob {
std::vector<std::filesystem::path> index_packages(const std::filesystem::path& root){
    std::vector<std::filesystem::path> out;
    for(const auto& e:std::filesystem::recursive_directory_iterator(root,std::filesystem::directory_options::skip_permission_denied)){
        if(!e.is_regular_file()) continue;
        auto ext=e.path().extension().string();
        std::transform(ext.begin(),ext.end(),ext.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
        if(ext==".upk"||ext==".umap"||ext==".u") out.push_back(e.path());
    }
    std::sort(out.begin(),out.end());return out;
}
}
