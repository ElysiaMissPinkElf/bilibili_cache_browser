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
        if (ImGui::MenuItem("修改FFMPEG路径", "默认为ffmpeg"))
            this->popupStatus = My_UI::UI::PopupType::ChangeFfmpegPath;
        if (ImGui::MenuItem("修改FFPLAY路径", "默认为ffplay"))
            this->popupStatus = My_UI::UI::PopupType::ChangeFfplayPath;
        if (ImGui::MenuItem("修改缓存目录"))
            this->popupStatus = My_UI::UI::PopupType::ChangeSourceDir;
        if (ImGui::MenuItem("修改输出目录"))
            this->popupStatus = My_UI::UI::PopupType::ChangeOutputDir;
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
    case My_UI::UI::PopupType::Wait:
    case My_UI::UI::PopupType::Close:
    default:
        break;
    }
    this->ChangeFfmpegPath();
    this->ChangeFfplayPath();
    this->ChangeSourceDir();
    this->ChangeOutputDir();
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
        ImGui::SameLine(); ImGui::Button("存储日志到输出目录下的log.txt");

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