// Stands in for the Mooncake framework: only what launcher_scene.h reads of an app.
#pragma once
#include <string>

namespace mooncake {

struct AppProps_t {
    struct {
        std::string name;
        void* icon = nullptr;
    } info;
    int appID = -1;
};

}  // namespace mooncake
