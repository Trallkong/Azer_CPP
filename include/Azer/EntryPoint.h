#pragma once

#include "Application.h"

#ifdef AZ_PLATFORM_WINDOWS

int main(int argc, char** argv) {

    auto* app = Azer::CreateApplication();
    app->Run();
    delete app;

    return 0;
}

#endif