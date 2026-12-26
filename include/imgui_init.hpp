#ifndef IMGUI_INIT
#define IMGUI_INIT

#include "helper.hpp"
#include "imgui.h"

namespace ImguiInit
{
    struct Init
    {
        int mainCode = 0;
        bool mainLoopSwitch = false;
        ImVec4 clear_color;
        Helper::CliConfigs cliConfigs;
    public:
        Init(void) = delete;
        Init(const Helper::CliConfigs &conf);
        void MainInit(void);
        bool GetMainloopSwitch(void);
        bool StartFrame(void);
        void Rendering(void);
        void Cleanup(void);
    };
}

#endif