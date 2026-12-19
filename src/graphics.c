#include "graphics.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

void Scene2D_Create(Scene2D *scene, int w, int h, int Pixeldepth)
{scene->width =w;
 scene->height =h;
 scene->depth = pixelDepth;
 scene->frameBufferSize = scene->width * scene->height * scene->depth;

}