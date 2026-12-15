#include <iostream>
#include "App.h"
#include <crtdbg.h>

constexpr long MEMORY_LEAK_ALLOCATION_ID = -1;

static void MemoryLeakDetector()
{
#ifdef _DEBUG
    _CrtSetDbgFlag(
        _CRTDBG_ALLOC_MEM_DF |
        _CRTDBG_LEAK_CHECK_DF
    );

    _CrtSetBreakAlloc(MEMORY_LEAK_ALLOCATION_ID);
#endif
}

int main()
{
    MemoryLeakDetector();

    App app;
    app.Run();

    return 0;
}