#include "helper_functions.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string.h>

ParseConfigResult HydrateFromParams(int argc, char **argv, struct Configs &args)
{
    if (argc < 2)
    {
        std::cout << "Error ! Invalid Arguments .\nExample : " << std::endl
            << "executable -s <sourceDir> -o <outputDir> [-l <pathToLog>] [-v] [-c] [--only-detect]" << std::endl
            << "\t-v : View Details ." << std::endl
            << "\t-c : Check if the output file name is duplicated ." << std::endl
            << "--only-detect : Statistics only, not executed ." << std::endl;
        std::cout << "Unfinished" << std::endl;
        return ParseConfigResult::Error;
    }
    for (int index = 1; index != argc;)
    {
        if (!strcmp(argv[index], "--help"))
        {
            std::cout << "Example:" << std::endl
                << "executable -s <sourceDir> -o <outputDir> [-l <pathToLog>] [-v] [-c] [--only-detect]" << std::endl
                << "\t-v : View Details ." << std::endl
                << "\t-c : Check if the output file name is duplicated ." << std::endl
                << "--only-detect : Statistics only, not executed ." << std::endl;
            return ParseConfigResult::PrintHelpText;
        }
        if (!strcmp(argv[index], "-s"))
        {
            if (index + 1 < argc && std::filesystem::exists(argv[index + 1]) && std::filesystem::is_directory(argv[index + 1]))
            {
                std::filesystem::directory_entry entry(argv[index + 1]);
                args.sourceDirectory = std::filesystem::weakly_canonical(entry.path().string()).string();
                index += 2;
                continue;
            }
            else
            {
                std::cerr << "Error Value ! 'sourceDir' Must Be A Directory ." << std::endl;
                std::cout << "Unfinished" << std::endl;
                return ParseConfigResult::Error;
            }
        }
        if (!strcmp(argv[index], "-o"))
        {
            if (index + 1 < argc && std::filesystem::exists(argv[index + 1]) && std::filesystem::is_directory(argv[index + 1]))
            {
                std::filesystem::directory_entry entry(argv[index + 1]);
                args.outputDirectory = std::filesystem::weakly_canonical(entry.path().string()).string();
                index += 2;
                continue;
            }
            else
            {
                std::cerr << "Error Value ! 'outputDir' Must Be A Directory ." << std::endl;
                std::cout << "Unfinished" << std::endl;
                return ParseConfigResult::Error;
            }
        }
        if (!strcmp(argv[index], "-l"))
        {
            if (index + 1 < argc && std::filesystem::exists(argv[index + 1]))
            {
                std::filesystem::directory_entry entry(argv[index + 1]);
                args.logfilePath = std::filesystem::weakly_canonical(entry.path().string()).string();
                index += 2;
                continue;
            }
            else
            {
                std::cerr << "Error Value ! 'pathToLog' Must Be A File ." << std::endl;
                std::cout << "Unfinished" << std::endl;
                return ParseConfigResult::Error;
            }
        }
        if (!strcmp(argv[index], "-t"))
        {
            if (index + 1 < argc && std::filesystem::exists(argv[index + 1]))
            {
                std::filesystem::directory_entry entry(argv[index + 1]);
                args.toolPath = std::filesystem::weakly_canonical(entry.path().string()).string();
                index += 2;
                continue;
            }
            else
            {
                std::cerr << "Error Value ! 'toolPath' Must Be A File ." << std::endl;
                std::cout << "Unfinished" << std::endl;
                return ParseConfigResult::Error;
            }
        }
        if (!strcmp(argv[index], "-v"))
        {
            args.isViewDetails = true;
            ++index;
            continue;
        }
        if (!strcmp(argv[index], "-c"))
        {
            args.isCheckDuplicatedFilename = true;
            ++index;
            continue;
        }
        if (!strcmp(argv[index], "--only-detect"))
        {
            args.isOnlyDetect = true;
            ++index;
            continue;
        }
        std::cerr << "Unknown Argument : " << argv[index] << std::endl;
        std::cout << "Unfinished" << std::endl;
        return ParseConfigResult::Error;
    }

    if (args.sourceDirectory.empty() || args.outputDirectory.empty() || args.toolPath.empty())
    {
        std::cerr << "Error : Lack Arguments ." << std::endl;
        std::cerr << "Details:\n"
            << "SourceDirectory : " << args.sourceDirectory << "\n"
            << "OutputDirectory : " << args.outputDirectory << "\n"
            << "LogFilePath : " << args.logfilePath << "\n"
            << "ToolPath : " << args.toolPath << std::endl;
        std::cout << "Unfinished" << std::endl;
        return ParseConfigResult::Error;
    }

    return ParseConfigResult::Normal;
}

std::vector<std::string> DetectJsonFile(const std::string &targetDirectory, const std::string &filename)
{
    std::vector<std::string> result;
    for (std::filesystem::recursive_directory_iterator iter(targetDirectory); iter != std::filesystem::end(iter); ++iter)
    {
        if (!iter->exists() || !iter->is_regular_file())
            continue;
        if (iter->path().filename().string() == filename)
            result.emplace_back(iter->path().parent_path().string());
    }
    return result;
}

nlohmann::json LoadJsonFromFile(const char *filePath)
{
    if (!std::filesystem::exists(filePath))
        return {};

    nlohmann::json result;
    std::ifstream fileStream(filePath);
    fileStream >> result;

    return result;
}

bool AppendLogToFile(const std::string &filePath, const std::string text)
{
    std::ofstream logFile(filePath, std::ios::ios_base::app);
    if (!logFile.is_open())
        return false;
    logFile << text;
    return true;
}

std::string AssembleArrayString(const char **source)
{
    std::string result;
    for (int index = 0; source[index] != NULL; ++index)
        result += std::string(" ") + source[index];
    return result;
}

bool CheckDuplicated(const std::vector<std::string> &ori, const std::string tar)
{
    for (const std::string &item : ori)
        if (item == tar)
            return true;
    return false;
}


bool isFileReadable_l(const std::string &path)
{
    std::error_code errorCode;
    if (!std::filesystem::exists(path, errorCode))
        return false;
    if (!std::filesystem::is_regular_file(path, errorCode))
        return false;
    std::ifstream file;
    file.open(path, std::ios::binary | std::ios::in);
    if (!file.is_open())
        return false;
    file.close();
    return true;
}
bool isDirectoryWriteable_l(const std::string &path)
{
    std::error_code errorCode;
    if (!std::filesystem::exists(path, errorCode))
        return false;
    if (!std::filesystem::is_directory(path, errorCode))
        return false;
    std::filesystem::path testFileName = std::filesystem::path(path) / "test.file";
    while (std::filesystem::exists(testFileName, errorCode))
        testFileName.append("_");
    if (errorCode)
        return false;
    std::ofstream test_file;
    test_file.open(testFileName, std::ios::binary | std::ios::out);
    if (!test_file.is_open())
        return false;
    test_file.close();
    std::filesystem::remove(testFileName, errorCode);
    return true;
}
bool isDirectoryReadable_l(const std::string &path)
{
    std::error_code errorCode;
    if (!std::filesystem::exists(path, errorCode))
        return false;
    if (!std::filesystem::is_directory(path, errorCode))
        return false;
    std::filesystem::directory_iterator iter(path, errorCode);
    if (errorCode)
        return false;
    return true;
}