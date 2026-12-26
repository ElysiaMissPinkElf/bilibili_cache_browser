#ifndef MY_PROCESS_PLAY_H
#define MY_PROCESS_PLAY_H

#include "subprocess.h"

namespace ProcPlay
{
    bool VideoPlayStart(const char *const tool_path, const char *const path_video, const char *const path_audio);

    bool VideoPlayIsAlive(void);

    bool VideoPlayStop(void);

    bool VideoPlayIsIdel(void);
}

#endif