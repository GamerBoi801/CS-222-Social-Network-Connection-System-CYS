// GIKI Connect  -  entry point  -  Owner: P4 (wiring only, keep this file small)
#include <iostream>
#include <stdexcept>
#include "services/AppState.h"
#include "services/Storage.h"
#include "services/AuditLog.h"
#include "ui/Console.h"
#include "ui/Menu.h"

int main() {
    Console::enableAnsiOnWindows();

    AppState app;
    app.dataDir = "data";
    AuditLog::init(app.dataDir + "/audit.log");

    // Load saved data; on the very first run, build the demo network from data/seed/.
    if (!Storage::loadAll(app)) {
        Console::printInfo("No saved data found - loading demo network...");
        Storage::seedDemoData(app);
    }

    // Console throws if stdin closes (Ctrl+D / end of a piped script); we still save.
    try {
        Menu::runMainMenu(app);
    } catch (const std::exception& e) {
        Console::printInfo(std::string("Input ended (") + e.what() + ") - saving and exiting.");
    }

    if (!Storage::saveAll(app)) {
        Console::printError("Could not save data to " + app.dataDir + "/");
    }
    std::cout << "Goodbye!\n";
    return 0;
}
