#include "stdafx.h"

#include <iostream>

#include "test/testvars.h"

int memTestRun()
{
    std::cout << helloStr;
    std::wcout << helloWStr;

    __debugbreak(); //work 

    return 0;
}
