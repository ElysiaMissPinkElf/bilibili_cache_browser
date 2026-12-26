#include "helper.hpp"

#include "helper_functions.hpp"
#include "nlohmann_json.hpp"
#include <string.h>

char Helper::ParseCliArguments(CliConfigs &conf, int argc, char **argv)
{
    char exit_code = 0;
    for (int index = 1; index != argc; ++index)
    {
        if (!strcmp("-wid", argv[index]))
        {
            if (index + 1 < argc)
            {
                int num = Helper::my_string_to_int(argv[index + 1]);
                if (num < 10 || num >5000) { printf("Invalid argument!\n"); continue; }
                conf.mainWindowWidth = num;
                printf("Setting main window width: %d.\n", conf.mainWindowWidth);
                ++index;
            }
            else
                printf("Argument after option %s does not exist!\n", argv[index]);
        }
        else if (!strcmp("-hei", argv[index]))
        {
            if (index + 1 < argc)
            {
                int num = Helper::my_string_to_int(argv[index + 1]);
                if (num < 10 || num >5000) { printf("Invalid argument!\n"); continue; }
                conf.mainWindowHeight = num;
                printf("Setting main window height: %d.\n", conf.mainWindowHeight);
                ++index;
            }
            else
                printf("Argument after option %s does not exist!\n", argv[index]);
        }
        else if (!strcmp("-f", argv[index]))
        {
            if (index + 1 < argc)
            {
                FILE *font = fopen(argv[index + 1], "r");
                if (!font) { printf("Font does not exist!\n"); continue; }
                fclose(font);
                conf.fontPath = argv[index + 1];
                printf("Loaded font: %s.\n", conf.fontPath.c_str());
                ++index;
            }
            else
                printf("Font path is empty!\n");
        }
        else if (!strcmp("--help", argv[index]))
        {
            printf("guide:\n"
                "executable [-f <font_file_path>] [-wid <width_number>] [-hei <height_number>]\n"
                "-f\t\t指定字体文件路径\n"
                "-wid,-hei\t分别指定宽度和高度\n");
            exit_code = 1;
        }
        else
            printf("Unknown argument: %s.\n", argv[index]);
    }
    return exit_code;
}

int Helper::my_string_to_int(const char *str)
{
    int result = 0;
    bool sign = true;
    if (*str == '-') { ++str; sign = false; }
    while (*str)
    {
        result = (*str - '0') + result * 10;
        ++str;
    }
    if (!sign) return -result;
    return result;
}

bool Helper::is_directory_writeable(const std::string &dirPath)
{
    return isDirectoryWriteable(dirPath);
}
bool Helper::is_file_readable(const std::string &filePath)
{
    return isFileReadable(filePath);
}

void Helper::EnsureTrailingSlash(std::string &dir)
{
    Helper::EnsureStandardPath(dir);
    if (dir[dir.size() - 1] != '/')
        dir.insert(dir.end(), '/');
}

void Helper::EnsureStandardPath(std::string &path)
{
    for (char &var : path)
        if (var == '\\')
            var = '/';
}

nlohmann::json Helper::LoadJsondataFromFile(const char *filePath)
{
    return LoadJsonFromFile(filePath);
}

std::vector<std::string> Helper::GetTargetFileDirectory(const char *searchDir, const char *targetFile)
{
    return DetectJsonFile(searchDir, targetFile);
}

void Utility::PrintStringArray(const char **str_arr)
{
    for (int index = 0; str_arr[index]; ++index)
        printf("%s ", str_arr[index]);
}

std::string Utility::CstringArrayToStdstringWithSpace(const char *const *str)
{
    std::string result;
    for (int index = 0; str[index]; ++index)
        result += str[index] + std::string(" ");
    return result;
}