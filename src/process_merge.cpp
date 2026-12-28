#include "process_merge.h"

#include "subprocess.h"
#include "helper.hpp"
#include "data.hpp"

int currentProcessStatus = 0, lastExitCode = 0xFFFF;
struct subprocess_s currentProcessHandle;
char cli_out_path[512] = { 0 };

bool ProcMerge::VideoMergeStart(const char *const tool_path, const char *const path_video, const char *const path_audio, const char *const out_dir, const char *const out_fName)
{
    if (currentProcessStatus)
        return false;
    if (!strcmp(path_audio, "NULL") || !strcmp(path_video, "NULL"))
    {
        Data::Log::AppendSystemEntry("音/视频文件缺失，无法合并。");
        return false;
    }

    cli_out_path[0] = 0;
    strcat(cli_out_path, out_dir);
    strcat(cli_out_path, out_fName);
    const char *cli[] =
    {
        tool_path,
        "-i",path_video,
        "-i",path_audio,
        "-map","0:v:0","-map","1:a:0","-c:v","copy","-c:a","copy","-movflags","+faststart",
        cli_out_path,
        "-loglevel","quiet","-y",
        NULL
    };
    /*
        std::string merge_command =
            this->data->ffmpeg_path +
            " -i \"" + iter->videoPath + "\""
            " -i \"" + iter->audioPath + "\""
            " -map 0:v -map 1:a"
            " -c copy"
            " -movflags +faststart"
            " \"" + this->data->output_directory + iter->outputFilename + "\""
            " -y";
        Helper::EnsureStandardPath(merge_command);
    */
    /*
const char *cli[] =
{
    args.toolPath.c_str() ,"-i", vid.c_str() ,"-i", aud.c_str() ,
    "-map" ,"0:v" ,"-map", "1:a" ,"-c:v", "copy" ,"-c:a", "copy", "-movflags" ,"+faststart",
    out.c_str(),"-y",NULL
};
    */
    const std::string cli_sstr = Utility::CstringArrayToStdstringWithSpace(cli);
    Data::Log::AppendSystemEntry("合并命令：" + cli_sstr);
    printf("%s\n", cli_sstr.c_str());

    const int subprocess_flags = subprocess_option_search_user_path | subprocess_option_inherit_environment;

    int return_code = subprocess_create(cli, subprocess_flags, &currentProcessHandle);
    Data::Log::AppendSystemEntry("创建合并子进程的返回代码：" + std::to_string(return_code));
    if (return_code)
        return false;
    Data::Log::AppendSystemEntry("合并子进程创建成功, 开始合并.\n");

    currentProcessStatus = 1;
    return true;
}

bool ProcMerge::VideoMergeStop(void)
{
    if (!currentProcessStatus)
        return false;

    if (subprocess_terminate(&currentProcessHandle))
        return false;
    if (subprocess_join(&currentProcessHandle, &lastExitCode))
        return false;
    if (subprocess_destroy(&currentProcessHandle))
        return false;

    currentProcessStatus = 0;
    return true;
}

bool ProcMerge::VideoMergeIsAlive(void)
{
    if (!currentProcessStatus)
        return false;
    if (subprocess_alive(&currentProcessHandle))
        return true;
    else
    {
        if (subprocess_join(&currentProcessHandle, &lastExitCode))
            return true;
        if (subprocess_destroy(&currentProcessHandle))
            return true;
        currentProcessStatus = 0;
        return false;
    }
}

bool ProcMerge::VideoMergeIsIdel(void)
{
    if (currentProcessStatus)
        return false;
    else
        return true;
}

int ProcMerge::VideoMergeGetLastExitCode(void)
{
    return lastExitCode;
}
