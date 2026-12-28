// Mine
#include "helper.hpp"
#include "my_ui.hpp"
#include "data.hpp"
#include "process_play.h"
#include "process_merge.h"
#include <stdio.h>
#include <string>

// Dear ImGui
#include "imgui_init.hpp"

#include "helper_functions.hpp"
#include <vector>

// 切换Windows控制台代码页以正确显示UTF8汉字
#ifdef __WIN32
#include <windows.h>
#endif

// Main code
int main(int argc, char **argv)
{
    // 默认载入的字体文件，可被-f选项覆盖。
    const char *defaultFont = "font.ttf";
    // 切换Windows控制台代码页以正确显示UTF8汉字
#ifdef __WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // 给Windows用户默认的字体文件
    defaultFont = "C:\\Windows\\Fonts\\simsun.ttc";
#endif

    // 初始化并获取数据。
    My_UI::UI ui { Data::GetMainData(),Data::GetLogRecord(),Data::GetVideoList() };

    // 解析传入参数
    Helper::CliConfigs cliConfigs { 800,450,defaultFont };
    if (Helper::ParseCliArguments(cliConfigs, Data::GetMainData(), argc, argv))
        return 0;

    // IMGUI初始化，封装了不同平台。
    ImguiInit::Init imguiInit { cliConfigs };
    imguiInit.MainInit();
    if (imguiInit.mainCode != 0)
        return imguiInit.mainCode;

    // 不产生、使用imgui.ini配置文件
    ImGuiIO &imgui_io_ref = ImGui::GetIO();
    imgui_io_ref.IniFilename = NULL;

    // 加载字体文件
    ui.LoadFontFromFile(cliConfigs.fontPath);

    // Main loop
    while (!imguiInit.GetMainloopSwitch())
    {
        if (imguiInit.StartFrame())
        {
            // My Code :
            ui.RenderUI();

            // Rendering
            imguiInit.Rendering();

            // Apply and Modify
            Data::MainData *conf = Data::GetMainData();
            // scan cache directory
            if (conf->isRefreshDirectory)
            {
                if (conf->cache_directory.empty() || conf->cache_directory == "NULL")
                    Data::Log::AppendSystemEntry("缓存目录不存在，请填写正确的目录。");

                else
                {
                    std::vector<Data::VideoItem> *video_list = Data::GetVideoList();
                    video_list->clear();
                    std::vector<std::string> list = Helper::GetTargetFileDirectory(conf->cache_directory.c_str(), "entry.json");
                    for (const std::string &dir : list)
                        video_list->emplace_back(dir);
                }
                conf->isRefreshDirectory = false;
            }
            // play video
            if (ProcPlay::VideoPlayIsIdel() && conf->isSelectedItem && conf->isSetPlayPending && !(conf->isSetMergePending))
                if (!ProcPlay::VideoPlayStart(conf->ffplay_path.c_str(), conf->selected_video_path.c_str(), conf->selected_audio_path.c_str()))
                {
                    Data::Log::AppendSystemEntry("播放失败！未知错误。");
                    conf->isSelectedItem = false;
                    conf->isSetPlayPending = false;
                }
            if (conf->isSelectedItem && conf->isSetPlayPending)
                if (!ProcPlay::VideoPlayIsAlive())
                {
                    Data::Log::AppendSystemEntry("视频播放完毕。\n [SYSTEM LOG] : 如播放失败请在合并后播放。\n\n");
                    conf->isSelectedItem = false;
                    conf->isSetPlayPending = false;
                }
            // merge video
            if (ProcMerge::VideoMergeIsIdel() && conf->isSelectedItem && conf->isSetMergePending && !(conf->isSetPlayPending))
            {
                if (conf->output_directory.empty() ||
                    conf->output_directory == "NULL")
                {
                    Data::Log::AppendSystemEntry("输出目录不存在，请填写正确的目录！");
                    conf->isSelectedItem = false;
                    conf->isSetMergePending = false;
                }
                else
                {
                    std::string currentItemOutFName = (*(Data::GetVideoList()))[conf->selectedItemOffset].outputFilename;
                    if (!ProcMerge::VideoMergeStart(conf->ffmpeg_path.c_str(), conf->selected_video_path.c_str(), conf->selected_audio_path.c_str(), conf->output_directory.c_str(), currentItemOutFName.c_str()))
                    {
                        Data::Log::AppendSystemEntry("合并失败！未知错误。");
                        conf->isSelectedItem = false;
                        conf->isSetMergePending = false;
                    }
                }
            }
            if (conf->isSelectedItem && conf->isSetMergePending)
                if (!ProcMerge::VideoMergeIsAlive())
                {
                    Data::Log::AppendSystemEntry("媒体文件合并完成，\n [SYSTEM LOG] : 退出代码 ： " + std::to_string(ProcMerge::VideoMergeGetLastExitCode()));
                    conf->isSelectedItem = false;
                    conf->isSetMergePending = false;
                }
        }
    }
    // ImGui Cleanup
    imguiInit.Cleanup();

    printf("END\n");

    return 0;
}