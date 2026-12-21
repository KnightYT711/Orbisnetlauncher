#include "graphics.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

void Scene2D_Create(Scene2D *scene, int w, int h, int pixelDepth)
{scene->width =w;
 scene->height =h;
 scene->depth = pixelDepth;
 scene->frameBufferSize = scene->width * scene->height * scene->depth;

}

bool Scene2D_Init(Scene2D *scene, size_t memSize, int numFrameBuffers)
{
    int rc;
    scene->video = sceVideoOutOpen(ORBIS_VIDEO_USER_MAIN, ORBIS_VIDEO_OUT_BUS_MAIN, 0, 0);
    scene->videoMem = NULL;
    if (scene->video < 0)

    {
         printf("failed to initialize video output!");
        return false;
        
    }
    if (!initFlipQueue(scene))
    {
        return false;
    }
    return true;
    
}
bool initFlipQueue(Scene2D *scene)
{
    int rc;

    rc = sceKernelCreateEqueue(&scene->flipQueue, "homebrew flip queue");

    if (rc < 0)
    {
        return false;
    }

    rc = sceVideoOutAddFlipEvent(scene->flipQueue, scene->video, 0);

    if (rc < 0)
    {
        return false;
    }

    return true;
}