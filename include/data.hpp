#ifndef MY_DATA_H
#define MY_DATA_H

#include <string>
#include <vector>
#include <deque>

namespace Data
{
    struct MainData
    {
    public:
        bool isRefreshDirectory;
        bool isSelectedItem;
        bool isSetPlayPending;
        bool isSetMergePending;

        int selectedItemOffset;

        std::string ffmpeg_path;
        std::string ffplay_path;
        std::string cache_directory;
        std::string output_directory;
        std::string selected_audio_path;
        std::string selected_video_path;


    public:
        MainData(void);
        static bool SetRefreshCacheDirectoryPending(void);
        static bool SetPlayPending(void);
        static bool SetMergePending(void);
        static bool SetSelectedItemOffset(int);
        static bool UpdateFfmpegPath(const char *);
        static bool UpdateFfplayPath(const char *);
        static bool UpdateCacheDirectory(const char *);
        static bool UpdateOutputDirectory(const char *);
        static bool ChangeSelectedItem(const char *, const char *);
    };


    struct Log
    {
    public:
        std::deque<std::string> globalLog;

    public:
        static void AppendEntry(const std::string &newEntry);
        static void AppendSystemEntry(const std::string &newEntry);
    };


    struct VideoItem
    {
        bool isChecked;
        bool isValid;
        std::string errorInformation;

        std::string jsonPath;
        std::string videoPath;
        std::string audioPath;

        std::string owner;
        std::string title;
        std::string part;
        long long avid;
        std::string bvid;
        short pageNum;
        short quality;

        std::string outputFilename;


    private:
        void InfillDataFromJsonfile(const std::string &file);
        void AssembleAndFormatOutputFilename(void);
    public:
        VideoItem(const std::string &jsonFileDirectory);
    };

    MainData *GetMainData(void);
    Log *GetLogRecord(void);
    std::vector<VideoItem> *GetVideoList(void);
}

#endif