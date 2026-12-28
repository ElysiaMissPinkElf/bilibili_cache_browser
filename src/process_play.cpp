#include "process_play.h"

#include <stdio.h>
#include <string.h>
#include "data.hpp"
#include "helper.hpp"

char current_process_status = 0;
struct subprocess_s current_process_handle;
char cli_cat[512] = { 0 };
char cli_path_tool[0xFF] = { 0 };

bool ProcPlay::VideoPlayStart(const char *const tool_path, const char *const path_video, const char *const path_audio)
{
    if (current_process_status)
        return false;
    if (!tool_path || !strcmp(tool_path, "NULL"))
    {
        Data::Log::AppendSystemEntry("工具路径为空。");
        return false;
    }
    if (!path_video || !strcmp(path_video, "NULL"))
    {
        Data::Log::AppendSystemEntry("视频路径为空。");
        return false;
    }
    if (!path_audio || !strcmp(path_audio, "NULL"))
    {
        Data::Log::AppendSystemEntry("音频路径为空。");
        return false;
    }
    if (strlen(tool_path) >= 0xFF)
    {
        Data::Log::AppendSystemEntry("工具路径过长，超过254个字符！");
        return false;
    }
    if (strlen(tool_path) + strlen(path_audio) + strlen(path_video) + 26 >= 512)
    {
        Data::Log::AppendSystemEntry("命令过长，超过511个字符。");
        return false;
    }

    cli_path_tool[0] = 0;
    strcat(cli_path_tool, tool_path);
    cli_cat[0] = 0;
    strcat(cli_cat, "movie=");
    strcat(cli_cat, path_video);
    strcat(cli_cat, "[out0];amovie=");
    strcat(cli_cat, path_audio);
    strcat(cli_cat, "[out1]");

    const char *cli[] =
    {
        cli_path_tool,
        "-f", "lavfi",
        "-loglevel","quiet",
        cli_cat,
        "-autoexit",
        NULL
    };
    const std::string cli_sstr = Utility::CstringArrayToStdstringWithSpace(cli);
    Data::Log::AppendSystemEntry("播放命令：" + cli_sstr);
    printf("%s\n", cli_sstr.c_str());

    const int subprocess_flags = subprocess_option_search_user_path | subprocess_option_inherit_environment;

    //ffplay -f lavfi "movie=video.m4s[out0];amovie=audio.m4s[out1]"

    int return_code = subprocess_create(cli, subprocess_flags, &current_process_handle);
    Data::Log::AppendSystemEntry("创建播放子进程的返回代码：" + std::to_string(return_code));
    if (return_code)
        return false;
    Data::Log::AppendSystemEntry("播放子进程创建成功, 开始播放.\n");

    current_process_status = 1;
    return true;
}

bool ProcPlay::VideoPlayIsAlive(void)
{
    if (!current_process_status)
        return false;
    if (subprocess_alive(&current_process_handle))
        return true;
    else
    {
        if (subprocess_join(&current_process_handle, NULL))
            return true;
        if (subprocess_destroy(&current_process_handle))
            return true;
        current_process_status = 0;
        return false;
    }
}

bool ProcPlay::VideoPlayStop(void)
{
    if (!current_process_status)
        return false;

    if (subprocess_terminate(&current_process_handle))
        return false;
    if (subprocess_join(&current_process_handle, NULL))
        return false;
    if (subprocess_destroy(&current_process_handle))
        return false;

    current_process_status = 0;
    return true;
}

bool ProcPlay::VideoPlayIsIdel(void)
{
    if (current_process_status)
        return false;
    else
        return true;
}
