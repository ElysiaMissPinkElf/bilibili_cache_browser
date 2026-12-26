#include "item.hpp"

#include <iostream>
#include <vector>
#include <sstream>
#include "nlohmann_json.hpp"
#include "helper_functions.hpp"
#include "utf8.h"


VideoItem::VideoItem::VideoItem(std::string jsonDirectory)
    :isValid(true), ErrorInfo("NULL"),
    jsonPath("NULL"), videoPath("NULL"), audioPath("NULL"),
    owner("NULL"), title("NULL"), part("NULL"), avid(-100), bvid("NULL"), pageNum(-100), quality(-100),
    outputFilename("NULL")
{
    if (!std::filesystem::exists(jsonDirectory))
        goto fail;
    if (!std::filesystem::exists(jsonDirectory + "/entry.json"))
        goto fail;

    this->jsonPath = jsonDirectory + "/entry.json";

    this->LoadFromJsonFile(jsonPath.c_str());
    if (this->owner == "NULL" || this->title == "NULL")
    {
    fail:
        this->isValid = false;
        this->ErrorInfo = jsonDirectory;
        return;
    }
    this->videoPath = jsonDirectory + "/" + std::to_string(this->quality) + "/video.m4s";
    this->audioPath = jsonDirectory + "/" + std::to_string(this->quality) + "/audio.m4s";

    if (!std::filesystem::exists(videoPath) || !std::filesystem::exists(audioPath))
        goto fail;

    this->FormaatFilename();
}

void VideoItem::VideoItem::LoadFromJsonFile(const char *filePath)
{
    nlohmann::json data = LoadJsonFromFile(filePath);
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

std::string VideoItem::VideoItem::AssembleFileName(void) const
{
    std::string result;
    result += this->owner; result += "_";
    result += this->title; result += "_";
    result += "P" + std::to_string(this->pageNum); result += "_";
    result += this->part; result += "_";
    result += this->bvid; result += "_";

    if (this->avid != -100)
        result += std::to_string(this->avid);
    else
        result += "NoAVID";
    result += "_";
    if (this->quality != -100)
        result += std::to_string(this->quality);
    else
        result += "NoQuality";

    result += ".mp4";
    return result;
}

void VideoItem::VideoItem::FormaatFilename(void)
{
    std::vector<std::string> illegalChars =
    {
        u8"/",std::string(1, '\0'),
        u8"<",  u8">",  u8":",  u8"\"",  u8"/",u8"\\", u8"|",  u8"?",  u8"*",std::string(1, '\0'),
        u8"<", u8">", u8":", u8"\"", u8"/", u8"\\", u8"|", u8"?", u8"*"
    };

    std::string name = this->AssembleFileName();
    std::string result;
    for (std::string::iterator iter = name.begin(); iter != name.end();)
    {
        std::string::iterator u8CharBeg = iter;
        utf8::next(iter, name.end());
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

void VideoItem::VideoItem::PrintDetails(void) const
{
    std::cout
        << "Status : " << (this->isValid ? "Valid" : "Invalid") << std::endl
        << "Error : " << (this->ErrorInfo == "NULL" ? "NoError" : this->ErrorInfo) << std::endl
        << "Author : " << this->owner << std::endl
        << "Title : " << this->title << std::endl
        << "Page : " << this->pageNum << std::endl
        << "SubTitle : " << this->part << std::endl
        << "BVID : " << this->bvid << std::endl
        << "AVID : " << this->avid << std::endl
        << "Quality : " << this->quality << std::endl
        << "VdieoPath : " << this->videoPath << std::endl
        << "AudioPath : " << this->audioPath << std::endl
        << "OutputFilename : " << this->outputFilename << std::endl;
}

std::string VideoItem::VideoItem::PrintDetailsAsString(void) const
{
    std::ostringstream text;
    text
        << "Status : " << (this->isValid ? "Valid" : "Invalid") << "\n"
        << "Error : " << (this->ErrorInfo == "NULL" ? "NoError" : this->ErrorInfo) << "\n"
        << "Author : " << this->owner << "\n"
        << "Title : " << this->title << "\n"
        << "Page : " << this->pageNum << "\n"
        << "SubTitle : " << this->part << "\n"
        << "BVID : " << this->bvid << "\n"
        << "AVID : " << this->avid << "\n"
        << "Quality : " << this->quality << "\n"
        << "VdieoPath : " << this->videoPath << "\n"
        << "AudioPath : " << this->audioPath << "\n"
        << "OutputFilename : " << this->outputFilename << "\n";
    return text.str();
}