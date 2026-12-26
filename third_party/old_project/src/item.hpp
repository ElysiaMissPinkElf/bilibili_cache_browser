#ifndef MY_ITEM_STRUCT
#define MY_ITEM_STRUCT

#include <string>
namespace VideoItem
{
    struct VideoItem
    {
    private:
        bool isValid;
        std::string ErrorInfo;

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
        void LoadFromJsonFile(const char *filePath);
        /// @brief 拼接用于输出的文件名。格式为：
        /// @brief {owner}_{title}_p{page}_{part}_[{bvid}]_[{avid}]_{quality}.mp4
        std::string AssembleFileName(void) const;
        void FormaatFilename(void);

    public:
        VideoItem(void) = delete;
        VideoItem(std::string jsonDirectory);
        void PrintDetails(void) const;
        std::string PrintDetailsAsString(void) const;
        inline bool GetStatus(void) const { return this->isValid; };
        inline std::string GetJsonPath(void) const { return this->jsonPath; };
        inline std::string GetVideoPath(void) const { return this->videoPath; };
        inline std::string GetAudioPath(void) const { return this->audioPath; };
        inline std::string GetOutputName(void) const { return this->outputFilename; };
    };
}

#endif