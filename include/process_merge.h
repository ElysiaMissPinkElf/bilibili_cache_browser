#ifndef MY_PROCESS_MERGE_H
#define MY_PROCESS_MERGE_H

#include "subprocess.h"

namespace ProcMerge
{
    bool VideoMergeStart(const char *const tool_path, const char *const path_video, const char *const path_audio, const char *const out_dir, const char *const out_fName);

    bool VideoMergeIsAlive(void);

    bool VideoMergeStop(void);

    bool VideoMergeIsIdel(void);

    int VideoMergeGetLastExitCode(void);
}

#endif