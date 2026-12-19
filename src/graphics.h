#include <stdbool.h>
#include <stddef.h>

typedef struct
{
int width;
int height;
int depth;
int frameBufferSize;
int video;
void *videoMem;
char *frameBuffers[2];
int activeFrameBufferIdx;
int allocatedFrameBuffers;
bool graphicsSystemInitialized;
int numFrameBuffers;
OrbisKernelEqueue flipQueue;
} Scene2D;
bool Scene2D_Init(Scene2D *scene, size_t memSize, int numFrameBuffers);