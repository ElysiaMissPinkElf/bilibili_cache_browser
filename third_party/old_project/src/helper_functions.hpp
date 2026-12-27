#ifndef MY_HELPER_H_OLD
#define MY_HELPER_H_OLD

#include "nlohmann_json.hpp"
#include <vector>
#include <string>

enum class ParseConfigResult
{
    Normal = 0,
    Error = -1,
    PrintHelpText = 1
};

struct Configs
{
    bool isViewDetails;
    bool isCheckDuplicatedFilename;
    bool isOnlyDetect;
    std::string sourceDirectory;
    std::string outputDirectory;
    std::string logfilePath;
    std::string toolPath;
};

/// @brief 检查传入参数是否合法，并写入传入的结构体引用。
/// @param argc 传入参数的数量。
/// @param argv C风格的字符串指针。
/// @return 是否成功。
ParseConfigResult HydrateFromParams(int argc, char **argv, struct Configs &args);

/// @brief 递归搜索给定目录下的所有名称为filename的文件所在目录。
/// @param targetDirectory 搜索的目录
/// @param filename 搜索的文件名
/// @return 返回所有符合要求的文件的目录的vector。
std::vector<std::string> DetectJsonFile(const std::string &targetDirectory, const std::string &filename);

nlohmann::json LoadJsonFromFile(const char *filePath);

/// @brief 将text的文本追加到日志文件filePath。
/// @param filePath 日志文件的路径。
/// @param text 需要追加的文本。
/// @return 是否成功的标志，成功返回true。文件不存在、打开失败等返回false。
bool AppendLogToFile(const std::string &filePath, const std::string text);

std::string AssembleArrayString(const char **source);

bool CheckDuplicated(const std::vector<std::string> &ori, const std::string tar);


bool isFileReadable_l(const std::string &path);
bool isDirectoryWriteable_l(const std::string &path);
bool isDirectoryReadable_l(const std::string &path);

#endif