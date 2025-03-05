#include "pch.h"

#if (_DEBUG)
// MEM LEAKS LIBRARIES (See _CrtMemCheckpoint for examples to check for mem leaks)
#include "windows.h"
#define _CRTDBG_MAP_ALLOC //to get more details
#include <cstdlib>  
#include <crtdbg.h>   //for malloc and free
#endif

//#include "AEEngine.h"
//#include "Utils/gsm.h"

// Main entry point
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow) {

#ifdef _DEBUG
    //_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    //_CrtSetBreakAlloc(15046); // Uncomment and replace param with the allocation number to break on specific leaks

    _CrtMemState sOld;
    _CrtMemState sNew;
    _CrtMemState sDiff;
    _CrtMemCheckpoint(&sOld); //take a snapshot

    // Initialize the engine
    AESysInit(hInstance, nCmdShow, 1600, 900, 1, 60, false, NULL);
    AESysSetWindowTitle("BREAK OUT");
    const char* iconFile("Assets/Icon/icon.ico");
    AESysSetWindowIcon(iconFile, 32, 32);

#else // release mode 
    AESysInit(hInstance, nCmdShow, 1600, 900, 0, 60, false, NULL);
    AESysSetWindowTitle("BREAK OUT");
    const char* iconFile("Assets/Icon/icon.ico");
    AESysSetWindowIcon(iconFile, 32, 32);

#endif


    // Declare the currentMap pointer as extern
    //extern Map* currentMap;  // Declaring the currentMap variable that is defined in map.cpp
    gGameRunning = 1;

    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);


    GameStateManagerInit();

    ////////////////////////////////////// Main Game Loop ////////////////////////////////////////////////
    while (gGameRunning) {
        AESysFrameStart();

        GameStateManagerUpdate(); // gsm starter call

        if (!AESysDoesWindowExist()) // in cases of crash
            gGameRunning = 0;

        AESysFrameEnd();
    }
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    // Clean up the current map
    if (currentMap) {
        delete currentMap;
        currentMap = nullptr; // Set to nullptr after deletion
    }

    GameStateManagerShutdown();
    AESysExit();

#ifdef _DEBUG
    _CrtMemCheckpoint(&sNew); //take a snapshot 
    if (_CrtMemDifference(&sDiff, &sOld, &sNew)) // if there is a difference
    {
        OutputDebugString("-----------_CrtMemDumpStatistics ---------\n");
        _CrtMemDumpStatistics(&sDiff);
        OutputDebugString("-----------_CrtMemDumpAllObjectsSince ---------\n");
        _CrtMemDumpAllObjectsSince(&sOld);
        OutputDebugString("-----------_CrtDumpMemoryLeaks ---------\n");
        _CrtDumpMemoryLeaks();
    }
    else
    {
        OutputDebugString(" ////////////////////////////////////////////////////// \n");
        OutputDebugString(" //                                                  // \n");
        OutputDebugString(" //                NO MEMORY LEAKS !!!               // \n");
        OutputDebugString(" //                                                  // \n");
        OutputDebugString(" ////////////////////////////////////////////////////// \n");
    }
#endif

    return 0;
}