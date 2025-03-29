//---------------------------------------------------------
// Main.cpp
// Code for main file with over arching game loop
// 
//  Author: Lai Jun Jie Clement ( junjieclement.lai@digipen.edu )
// 
//	Collaborators: 
// 
//---------------------------------------------------------
// MIT License
// 
// Copyright © 2025 DigiPen Institute of Technology
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//---------------------------------------------------------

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