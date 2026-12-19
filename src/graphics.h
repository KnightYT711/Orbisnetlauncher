#include <stdbool.h>
typedef struct
{
int width;
int height;
int depth;
int frameBufferSize;
int video;
char *frameBuffers[2];
int activeFrameBufferIdx;
int allocatedFrameBuffers;
bool graphicsSystemInitialized;
} Scene2D;
bool Scene2D_Init(void);