#ifndef MY_UI_HEADER
#define MY_UI_HEADER

#include "data.hpp"
#include <string>
#include <vector>

namespace My_UI
{
    struct UI
    {
    private:
        enum class PopupType :short
        {
            Wait = -1, Close = 0, ChangeSourceDir = 1, ChangeOutputDir = 2, ChangeFfmpegPath = 3, ChangeFfplayPath = 4, ShowHelpText
        };


    private:
        PopupType popupStatus;

        std::string tempInput;

        const Data::MainData *data;
        const Data::Log *log;
        const std::vector<Data::VideoItem> *videoList;


    private:
        void Menubar(void);

        void PopupWindow(void);

        void ChangeFfmpegPath(void);
        void ChangeFfplayPath(void);
        void ChangeSourceDir(void);
        void ChangeOutputDir(void);

        void ShowHelpText(void);

        void ShowVideoList(void);


    public:
        UI(Data::MainData *data_ptr, Data::Log *logPtr, std::vector<Data::VideoItem> *videoListPtr);
        bool LoadFontFromFile(const std::string &path)const;
        void RenderUI(void);
    };
}

#endif