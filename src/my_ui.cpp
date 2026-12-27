#include "my_ui.hpp"

#include "helper.hpp"
#include "imgui.h"
#include "imgui_stdlib.h"
#include <string>

My_UI::UI::UI(Data::MainData *data_ptr, Data::Log *logPtr, std::vector<Data::VideoItem> *videoListPtr)
    :popupStatus(My_UI::UI::PopupType::Close),
    tempInput(""),
    data(data_ptr), log(logPtr), videoList(videoListPtr) {};

void My_UI::UI::Menubar(void)
{
    ImGui::BeginMainMenuBar();
    if (ImGui::BeginMenu("菜单"))
    {
        if (ImGui::MenuItem("修改FFMPEG可执行文件路径", "默认为ffmpeg"))
            this->popupStatus = My_UI::UI::PopupType::ChangeFfmpegPath;
        if (ImGui::MenuItem("修改FFPLAY可执行文件路径", "默认为ffplay"))
            this->popupStatus = My_UI::UI::PopupType::ChangeFfplayPath;
        if (ImGui::MenuItem("修改缓存目录"))
            this->popupStatus = My_UI::UI::PopupType::ChangeSourceDir;
        if (ImGui::MenuItem("修改输出目录"))
            this->popupStatus = My_UI::UI::PopupType::ChangeOutputDir;
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("关于"))
    {
        if (ImGui::MenuItem("帮助", "使用教程"))
            this->popupStatus = My_UI::UI::PopupType::ShowHelpText;
        ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
}

void My_UI::UI::ChangeFfmpegPath(void)
{
    if (ImGui::BeginPopupModal("修改FFMPEG路径"))
    {
        ImGui::InputText("##change_ffmpeg_path", &this->tempInput);
        ImGui::Separator();
        if (ImGui::Button("填入原路径以便修改、拷贝"))
            this->tempInput = this->data->ffmpeg_path;
        ImGui::Separator();
        if (ImGui::Button("  取  消  "))
        {
            this->popupStatus = My_UI::UI::PopupType::Close;
            ImGui::CloseCurrentPopup();
            this->tempInput.clear();
        }ImGui::SameLine();
        if (ImGui::Button("  确  定  "))
        {
            Data::MainData::UpdateFfmpegPath(this->tempInput.c_str());
            this->popupStatus = My_UI::UI::PopupType::Close;
            ImGui::CloseCurrentPopup();
            this->tempInput.clear();
        }
        ImGui::EndPopup();
    }
}
void My_UI::UI::ChangeFfplayPath(void)
{
    if (ImGui::BeginPopupModal("修改FFPLAY路径"))
    {
        ImGui::InputText("##change_ffplay_path", &this->tempInput);
        ImGui::Separator();
        if (ImGui::Button("填入原路径以便修改、拷贝"))
            this->tempInput = this->data->ffplay_path;
        ImGui::Separator();
        if (ImGui::Button("  取  消  "))
        {
            this->popupStatus = My_UI::UI::PopupType::Close;
            ImGui::CloseCurrentPopup();
            this->tempInput.clear();
        }ImGui::SameLine();
        if (ImGui::Button("  确  定  "))
        {
            Data::MainData::UpdateFfplayPath(this->tempInput.c_str());
            this->popupStatus = My_UI::UI::PopupType::Close;
            ImGui::CloseCurrentPopup();
            this->tempInput.clear();
        }
        ImGui::EndPopup();
    }
}
void My_UI::UI::ChangeSourceDir(void)
{
    if (ImGui::BeginPopupModal("修改缓存目录"))
    {
        ImGui::InputText("##changeSourceDir", &this->tempInput);
        ImGui::Separator();
        if (ImGui::Button("填入原目录以便修改、拷贝"))
            this->tempInput = this->data->cache_directory;
        ImGui::Separator();
        if (ImGui::Button("取消"))
        {
            this->popupStatus = My_UI::UI::PopupType::Close;
            ImGui::CloseCurrentPopup();
            this->tempInput.clear();
        }ImGui::SameLine();
        if (ImGui::Button("确定"))
        {
            Data::MainData::UpdateCacheDirectory(tempInput.c_str());
            this->popupStatus = My_UI::UI::PopupType::Close;
            ImGui::CloseCurrentPopup();
            this->tempInput.clear();
        }
        ImGui::EndPopup();
    }
}
void My_UI::UI::ChangeOutputDir(void)
{
    if (ImGui::BeginPopupModal("修改输出目录"))
    {
        ImGui::InputText("##changeOutputDir", &this->tempInput);
        ImGui::Separator();
        if (ImGui::Button("填入原目录以便修改、拷贝"))
            this->tempInput = this->data->output_directory;
        ImGui::Separator();
        if (ImGui::Button("取消"))
        {
            this->popupStatus = My_UI::UI::PopupType::Close;
            ImGui::CloseCurrentPopup();
            this->tempInput.clear();
        }ImGui::SameLine();
        if (ImGui::Button("确定"))
        {
            Data::MainData::UpdateOutputDirectory(this->tempInput.c_str());
            this->popupStatus = My_UI::UI::PopupType::Close;
            ImGui::CloseCurrentPopup();
            this->tempInput.clear();
        }
        ImGui::EndPopup();
    }
}
void My_UI::UI::ShowHelpText(void)
{
    if (ImGui::BeginPopupModal("帮助文本", 0, ImGuiWindowFlags_HorizontalScrollbar))
    {
        ImGui::Text(
            "### 使用方法\n"
            "\n### 简介\n"
            "- 程序的主要功能依赖ffmpeg和ffplay的可执行文件，程序内会调用他们创建子进程完成播放、合并的任务。\n"
            "- 也可以作为缓存目录查看器，扫描到的项目会展示所在目录。\n"
            "- 通过左上角按钮弹出的窗体都可以自由移动、拉伸。\n"
            "\n### 启动\n"
            "- 程序启动时会从当前工作目录下查找、加载'font.ttf'字体文件。也可以通过 - f path / to / font设定。如果没有字体会导致汉字显示异常（一串问号）。\n"
            "- 其它启动参数详情在左上角“关于”->“帮助”中详细列出。也可以使用--help获取。\n"
            "\n### 使用\n"
            "- 通过左上角“菜单”配置ffmpeg和ffplay可执行文件路径，分别用于“合并”和“播放”。如果已位于环境变量可省略。\n"
            "- 浏览与播放时必须设定缓存目录\n"
            "- 需要合并时必须这定输出目录。\n"
            "\n### 注意事项\n"
            "- 留意日志窗口的输出，操作反馈会呈现在那里。\n"
            "- 缓存目录必须保持B站默认结构，程序依赖此结构。\n"
            "- 所有路径都支持绝对路径和相对路径，建议使用绝对路径，更加直观。\n"
            "- 如果使用相对路径，路径基准是“工作目录”而非“可执行文件所在目录”，使用时注意。\n"
            "- 不要在磁盘根目录下直接扫描，单线程程序会卡住直到遍历整个磁盘。\n"
            "- 经测试，使用版本号为7.1.4的ffplay在Windows上无法播放。\n"
        );
        ImGui::Separator();
        if (ImGui::Button("了解"))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

void My_UI::UI::PopupWindow(void)
{
    switch (this->popupStatus)
    {
    case My_UI::UI::PopupType::ChangeFfmpegPath:
        ImGui::OpenPopup("修改FFMPEG路径");
        this->popupStatus = My_UI::UI::PopupType::Wait;
        break;
    case My_UI::UI::PopupType::ChangeFfplayPath:
        ImGui::OpenPopup("修改FFPLAY路径");
        this->popupStatus = My_UI::UI::PopupType::Wait;
        break;
    case My_UI::UI::PopupType::ChangeSourceDir:
        ImGui::OpenPopup("修改缓存目录");
        this->popupStatus = My_UI::UI::PopupType::Wait;
        break;
    case My_UI::UI::PopupType::ChangeOutputDir:
        ImGui::OpenPopup("修改输出目录");
        this->popupStatus = My_UI::UI::PopupType::Wait;
        break;
    case My_UI::UI::PopupType::ShowHelpText:
        ImGui::OpenPopup("帮助文本");
        this->popupStatus = My_UI::UI::PopupType::Wait;
        break;
    case My_UI::UI::PopupType::Wait:
    case My_UI::UI::PopupType::Close:
    default:
        break;
    }
    this->ChangeFfmpegPath();
    this->ChangeFfplayPath();
    this->ChangeSourceDir();
    this->ChangeOutputDir();
    this->ShowHelpText();
}

bool My_UI::UI::LoadFontFromFile(const std::string &path)const
{
    FILE *font_file = fopen(path.c_str(), "r");
    if (font_file)
    {
        ImGuiIO &io = ImGui::GetIO();
        io.Fonts->AddFontFromFileTTF(path.c_str(), 0.0F, nullptr, io.Fonts->GetGlyphRangesChineseFull());
        fclose(font_file);
        return true;
    }
    fprintf(stderr, "WARNING : Can't load font ! File is not exists .\n"
        "path : ");
    fprintf(stderr, path.c_str());
    fprintf(stderr, "\n");
    return false;
}

void My_UI::UI::ShowVideoList(void)
{
    for (std::vector<Data::VideoItem>::const_iterator iter = this->videoList->cbegin(); iter != this->videoList->cend(); ++iter)
    {
        ImGui::Text(iter->owner.c_str());
        ImGui::SameLine();
        ImGui::Text("--");
        ImGui::SameLine();
        ImGui::Text(iter->title.c_str());
        ImGui::SameLine();
        ImGui::Text("  --  ");
        ImGui::SameLine();
        ImGui::Text(iter->jsonPath.c_str());
        ImGui::SameLine();
        std::ptrdiff_t current_obj_offset = iter - this->videoList->cbegin();

        ImGui::NewLine();
        if (ImGui::Button((std::string("播放##video_play") + std::to_string((long long)current_obj_offset)).c_str()))
        {
            if (Data::MainData::SetPlayPending())
                if (!Data::MainData::ChangeSelectedItem(iter->audioPath.c_str(), iter->videoPath.c_str()))
                    Data::Log::AppendSystemEntry("播放失败！请关闭当前播放窗口后再试。\n"
                        " [SYSTEM LOG] : 详情：\n"
                        " [SYSTEM LOG] : " + iter->audioPath + "\n"
                        " [SYSTEM LOG] : " + iter->videoPath + "\n\n");
                else Data::MainData::SetSelectedItemOffset(current_obj_offset);
            else Data::Log::AppendSystemEntry("请等待当前任务执行完毕！");
        }ImGui::SameLine();
        if (ImGui::Button((std::string("合并##video_marge") + std::to_string((long long)current_obj_offset)).c_str()))
        {
            if (Data::MainData::SetMergePending())
                if (!Data::MainData::ChangeSelectedItem(iter->audioPath.c_str(), iter->videoPath.c_str()))
                    Data::Log::AppendSystemEntry("合并失败！请等待当前合并进程结束后再试。\n"
                        " [SYSTEM LOG] : 详情：\n"
                        " [SYSTEM LOG] : " + iter->audioPath + "\n"
                        " [SYSTEM LOG] : " + iter->videoPath + "\n\n");
                else Data::MainData::SetSelectedItemOffset(current_obj_offset);
            else Data::Log::AppendSystemEntry("请等待当前任务执行完毕！");
        }

        // error information
        if (iter->errorInformation != "NULL")
        {
            ImGui::SameLine(); ImGui::Text("ERROR : "); ImGui::SameLine(); ImGui::Text(iter->errorInformation.c_str());
        }
    }
}

void My_UI::UI::RenderUI(void)
{
    ImVec2 frameSize = ImGui::GetIO().DisplaySize;
    float menuBarHeight = ImGui::GetFrameHeight();

    this->Menubar();

    this->PopupWindow();

    static bool isShowLogWindow = true, isLogAutoScroll = true;
    ImVec2 listWindowSize { 0,0 }, listWindowPos { 0,0 };
    {
        ImGui::SetNextWindowPos(ImVec2(0, menuBarHeight));
        if (isShowLogWindow)
            ImGui::SetNextWindowSize(ImVec2(frameSize.x, (frameSize.y - menuBarHeight) * 0.6));
        else
            ImGui::SetNextWindowSize(ImVec2(frameSize.x, frameSize.y - menuBarHeight));
        ImGui::Begin("项目列表", nullptr, ImGuiWindowFlags_HorizontalScrollbar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
        listWindowSize = ImGui::GetWindowSize();
        listWindowPos = ImGui::GetWindowPos();

        ImGui::Text(("缓存目录：" + this->data->cache_directory).c_str());
        ImGui::Text(("输出目录：" + this->data->output_directory).c_str());

        if (ImGui::Button("扫描缓存目录"))
            Data::MainData::SetRefreshCacheDirectoryPending();
        std::string size = std::to_string(this->videoList->size());
        ImGui::SameLine(); ImGui::Text(("扫描到" + size + "个项目").c_str());

        ImGui::SameLine(); ImGui::Checkbox("日志窗口", &isShowLogWindow);
        ImGui::SameLine(); ImGui::Checkbox("日志自动滚动", &isLogAutoScroll);
        //ImGui::SameLine(); ImGui::Button("存储日志到输出目录下的log.txt");

        ImGui::Separator();

        this->ShowVideoList();

        ImGui::End();
    }
    if (isShowLogWindow)
    {
        ImGui::SetNextWindowPos(ImVec2(0, listWindowPos.y + listWindowSize.y));
        ImGui::SetNextWindowSize(ImVec2(frameSize.x, frameSize.y - menuBarHeight - listWindowSize.y));
        ImGui::Begin("日志输出", nullptr, ImGuiWindowFlags_HorizontalScrollbar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoFocusOnAppearing);

        for (const std::string &str : this->log->globalLog)
            ImGui::TextUnformatted(str.c_str());

        if (isLogAutoScroll)
            ImGui::SetScrollY(ImGui::GetScrollMaxY());

        ImGui::End();
    }
}