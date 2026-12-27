#ifndef MY_HELPER_H
#define MY_HELPER_H

#include "data.hpp"
#include <nlohmann_json.hpp>
#include <string>

namespace Helper
{
    struct CliConfigs
    {
        int mainWindowWidth;
        int mainWindowHeight;
        std::string fontPath;
    };
    char ParseCliArguments(CliConfigs &conf, Data::MainData *, int argc, char **argv);

    int my_string_to_int(const char *str);

    bool is_directory_writeable(const std::string &dirPath);
    bool is_file_readable(const std::string &filePath);
    bool isDirectoryReadable(const std::string &dir);

    void EnsureTrailingSlash(std::string &dir);

    void EnsureStandardPath(std::string &path);

    nlohmann::json LoadJsondataFromFile(const char *filePath);

    std::vector<std::string> GetTargetFileDirectory(const char *searchDir, const char *targetFile);
}

namespace Utility
{
    void PrintStringArray(const char **str_arr);
    std::string CstringArrayToStdstringWithSpace(const char *const *str);
}

#endif