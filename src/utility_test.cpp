#include <stdio.h>
#include <string.h>

#include "process_play.h"

int main(void)
{
    if (ProcPlay::VideoPlayStart("ffplay","/run/media/regularuser/WinLinTrans/temp_download/bili_cache/1055920440/c_1599210373/80/video.m4s",
        "/run/media/regularuser/WinLinTrans/temp_download/bili_cache/1055920440/c_1599210373/80/audio.m4s"))
    {
        printf("ALIVE......\n");
        while (ProcPlay::VideoPlayIsAlive());
        printf("EXITED\n");

    }

    printf("\ncompleted\n");

    return 0;
}