#include "core/application.h"

int main() {
    auto& app = mmo::Application::Instance();
    app.Initialize();
    app.Run();
    app.Shutdown();
    return 0;
}