#include "helper.hpp"

#include "helper_functions.hpp"
#include "nlohmann_json.hpp"
#include <string.h>

char Helper::ParseCliArguments(CliConfigs &conf, Data::MainData *mainConf, int argc, char **argv)
{
    char exit_code = 0;
    for (int index = 1; index != argc; ++index)
    {
        if (!strcmp("--width", argv[index]) || !strcmp("-w", argv[index]))
        {
            if (index + 1 < argc)
            {
                int num = Helper::my_string_to_int(argv[index + 1]);
                if (num < 10 || num >5000) { printf("无效的参数！\n"); continue; }
                conf.mainWindowWidth = num;
                printf("设置主窗体宽度: %d.\n", conf.mainWindowWidth);
                ++index;
            }
            else
                printf("请在%s后填写要设置的宽度！\n", argv[index]);
        }
        else if (!strcmp("--height", argv[index]) || !strcmp("-h", argv[index]))
        {
            if (index + 1 < argc)
            {
                int num = Helper::my_string_to_int(argv[index + 1]);
                if (num < 10 || num >5000) { printf("Invalid argument!\n"); continue; }
                conf.mainWindowHeight = num;
                printf("设置主窗体高度: %d.\n", conf.mainWindowHeight);
                ++index;
            }
            else
                printf("请在%s后填写要设置的高度！\n", argv[index]);
        }
        else if (!strcmp("--font", argv[index]) || !strcmp("-f", argv[index]))
        {
            if (index + 1 < argc)
            {
                FILE *font = fopen(argv[index + 1], "r");
                if (!font) { printf("字体文件不存在！\n"); continue; }
                fclose(font);
                conf.fontPath = argv[index + 1];
                printf("已加载字体文件：%s.\n", conf.fontPath.c_str());
                ++index;
            }
            else
                printf("请在%s后填写字体文件的路径！\n", argv[index]);
        }
        else if (!strcmp("--cache-directory", argv[index]) || !strcmp("-c", argv[index]))
        {
            if (index + 1 < argc)
            {
                if (Helper::isDirectoryReadable(argv[index + 1]))
                    mainConf->cache_directory = argv[index + 1];
                else
                    printf("指定的缓存目录不可读，请重新指定。");
                index++;
            }
            else
                printf("请填写缓存目录！\n");
        }
        else if (!strcmp("--output-directory", argv[index]) || !strcmp("-o", argv[index]))
        {
            if (index + 1 < argc)
            {
                if (Helper::is_directory_writeable(argv[index + 1]))
                    mainConf->output_directory = argv[index + 1];
                else
                    printf("指定的输出目录不可写，请重新指定。");
                index++;
            }
            else
                printf("请填写输出目录！\n");
        }
        else if (!strcmp("--help", argv[index]))
        {
            printf("guide:\n"
                "executable [-f <font_file_path>] [-w <width_number>] [-h <height_number>] [-c <path/to/cache_dir>] [-o <path/to/output_dir>]\n"
                "--font 或 -f\t\t\t指定字体文件路径\n\n"
                "--width 或 -w\t\t\t指定启动时的窗体宽度\n\n"
                "--height 或 -h\t\t\t指定启动时的窗体高度\n\n"
                "--cache-directory 或 -c\t\t指定启动时填入的缓存目录（必须可读）\n\n"
                "--output-directory 或 -o\t指定启动时填入的输出目录（必须可写）\n");
            exit_code = 1;
        }
        else
            printf("无法识别的选项: %s.\n", argv[index]);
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
    return isDirectoryWriteable_l(dirPath);
}
bool Helper::is_file_readable(const std::string &filePath)
{
    return isFileReadable_l(filePath);
}
bool Helper::isDirectoryReadable(const std::string &dir)
{
    return isDirectoryReadable_l(dir);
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