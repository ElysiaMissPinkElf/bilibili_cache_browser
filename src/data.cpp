#include "data.hpp"

#include "helper.hpp"
#include "process_play.h"
#include <nlohmann_json.hpp>
#include "utf8.h"

Data::MainData::MainData(void)
    :isRefreshDirectory(false), isSelectedItem(false), isSetPlayPending(false), isSetMergePending(false),
    selectedItemOffset(-1),
    ffmpeg_path("ffmpeg"), ffplay_path("ffplay"),
    cache_directory("“扫描”前务必通过“菜单”修改为合法目录，否则会导致程序崩溃或未定义的行为！"), output_directory("“合并”前务必通过“菜单”修改为合法目录，否则会导致程序崩溃或未定义的行为！"),
    selected_audio_path(""), selected_video_path("")
{}

bool Data::MainData::SetRefreshCacheDirectoryPending(void)
{
    Data::MainData *main_data = Data::GetMainData();
    main_data->isRefreshDirectory = true;
    return true;
}
bool Data::MainData::SetPlayPending(void)
{
    Data::MainData *main_data = Data::GetMainData();
    if (main_data->isSetMergePending)
        return false;
    main_data->isSetPlayPending = true;
    return true;
}
bool Data::MainData::SetMergePending(void)
{
    Data::MainData *main_data = Data::GetMainData();
    if (main_data->isSetPlayPending)
        return false;
    main_data->isSetMergePending = true;
    return true;
}
bool Data::MainData::SetSelectedItemOffset(int offset)
{
    Data::MainData *main_data = Data::GetMainData();
    main_data->selectedItemOffset = offset;
    return true;
}
bool Data::MainData::UpdateFfmpegPath(const char *new_path)
{
    Data::MainData *main_data = Data::GetMainData();
    main_data->ffmpeg_path = new_path;
    return true;
}
bool Data::MainData::UpdateFfplayPath(const char *new_path)
{
    Data::MainData *main_data = Data::GetMainData();
    main_data->ffplay_path = new_path;
    return true;
}
bool Data::MainData::ChangeSelectedItem(const char *newAudioPath, const char *newVideoPath)
{
    Data::MainData *main_data = Data::GetMainData();
    if (!ProcPlay::VideoPlayIsIdel())
        return false;
    main_data->selected_audio_path = newAudioPath;
    main_data->selected_video_path = newVideoPath;
    main_data->isSelectedItem = true;
    return true;
}
bool Data::MainData::UpdateCacheDirectory(const char *new_dir)
{
    if (!Helper::is_directory_writeable(new_dir) && !Helper::is_file_readable(new_dir))
        return false;
    Data::MainData *main_data = Data::GetMainData();
    std::string tmp_str = new_dir;
    Helper::EnsureTrailingSlash(tmp_str);
    main_data->cache_directory = tmp_str;
    return true;
}
bool Data::MainData::UpdateOutputDirectory(const char *new_dir)
{
    if (!Helper::is_directory_writeable(new_dir) && !Helper::is_file_readable(new_dir))
        return false;
    Data::MainData *main_data = Data::GetMainData();
    std::string tmp_str = new_dir;
    Helper::EnsureTrailingSlash(tmp_str);
    main_data->output_directory = tmp_str;
    return true;
}

void Data::Log::AppendEntry(const std::string &newEntry)
{
    Data::Log *log = Data::GetLogRecord();
    if (log->globalLog.size() > 512)
        log->globalLog.pop_front();
    log->globalLog.emplace_back(newEntry);
}
void Data::Log::AppendSystemEntry(const std::string &newEntry)
{
    Data::Log::AppendEntry(" [SYSTEM LOG] : " + newEntry);
}

Data::VideoItem::VideoItem(const std::string &jsonFileDirectory)
    :isChecked(false), isValid(true), errorInformation("NULL"),
    owner("NULL"), title("NULL"), part("NULL"), avid(-10101), bvid("NULL"),
    pageNum(-10101), quality(-10101),
    outputFilename("NULL")
{
    // 检测目录与JSON文件
    if (!Helper::is_directory_writeable(jsonFileDirectory))
    {
        this->errorInformation = "视频条目目录无法使用！";
        goto fail;
    }
    if (!Helper::is_file_readable(jsonFileDirectory + "/entry.json"))
    {
        this->errorInformation = "JSON条目文件无法读取！";
        goto fail;
    }

    // 记录JSON文件路径
    this->jsonPath = jsonFileDirectory + "/entry.json";

    // 从JSON文件填充数据
    this->InfillDataFromJsonfile(this->jsonPath);
    if (this->owner == "NULL" || this->title == "NULL" || this->quality == -10101)
    {
        this->errorInformation = "JSON文件损坏/无法读取！";
        goto fail;
    }

    // 记录视频文件路径与音频文件路径
    this->videoPath = jsonFileDirectory + "/" + std::to_string(this->quality) + "/" + "video.m4s";
    this->audioPath = jsonFileDirectory + "/" + std::to_string(this->quality) + "/" + "audio.m4s";

    // 检测视频文件与音频文件是否可读
    if (!Helper::is_file_readable(this->videoPath) || !Helper::is_file_readable(this->audioPath))
    {
        this->errorInformation = "视频/音频文件无法读取！";
        goto fail;
    }

    this->AssembleAndFormatOutputFilename();

    // 失败
fail:
    this->isChecked = false;
    this->isValid = false;
    return;
}

void Data::VideoItem::InfillDataFromJsonfile(const std::string &file)
{
    nlohmann::json data = Helper::LoadJsondataFromFile(file.c_str());

    if (data.empty())
        return;
    if (data.contains("owner_name"))
        this->owner = data["owner_name"].get<std::string>();
    if (data.contains("title"))
        this->title = data["title"].get<std::string>();
    if (data.contains("page_data"))
        this->part = data["page_data"].at("part").get<std::string>();
    if (data.contains("avid"))
        this->avid = data["avid"].get<long long>();
    if (data.contains("bvid"))
        this->bvid = data["bvid"].get<std::string>();
    if (data.contains("page_data"))
        this->pageNum = data["page_data"].at("page").get<short>();
    if (data.contains("video_quality"))
        this->quality = data["video_quality"].get<short>();
}

void Data::VideoItem::AssembleAndFormatOutputFilename(void)
{
    // 拼接文件名
    std::string assembleResult;
    assembleResult += this->owner; assembleResult += "_";
    assembleResult += this->title; assembleResult += "_";
    assembleResult += "P" + std::to_string(this->pageNum); assembleResult += "_";
    assembleResult += this->part; assembleResult += "_";
    assembleResult += this->bvid; assembleResult += "_";

    if (this->avid != -100)
        assembleResult += std::to_string(this->avid);
    else
        assembleResult += "NoAVID";
    assembleResult += "_";
    if (this->quality != -100)
        assembleResult += std::to_string(this->quality);
    else
        assembleResult += "NoQuality";

    assembleResult += ".mp4";

    // 剔除非法字符
    std::vector<std::string> illegalChars =
    {
        u8"/",std::string(1, '\0'),
        u8"<",  u8">",  u8":",  u8"\"",  u8"/",u8"\\", u8"|",  u8"?",  u8"*",std::string(1, '\0'),
        u8"<", u8">", u8":", u8"\"", u8"/", u8"\\", u8"|", u8"?", u8"*"
    };

    std::string result;
    for (std::string::iterator iter = assembleResult.begin(); iter != assembleResult.end();)
    {
        std::string::iterator u8CharBeg = iter;
        utf8::next(iter, assembleResult.end());
        std::string currentChar = std::string(u8CharBeg, iter);

        for (const std::string &illegalChar : illegalChars)
        {
            if (illegalChar == currentChar)
                currentChar.clear();
        }
        result += currentChar;
    }
    this->outputFilename = result;
}

Data::MainData *Data::GetMainData(void)
{
    static Data::MainData main_data;
    return &main_data;
}

Data::Log *Data::GetLogRecord(void)
{
    static Data::Log logRecord;
    return &logRecord;
}

std::vector<Data::VideoItem> *Data::GetVideoList(void)
{
    static std::vector<Data::VideoItem> video_list;
    return &video_list;
}