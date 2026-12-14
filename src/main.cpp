// GIKI Connect  -  entry point  -  Owner: P4 (wiring only, keep this file small)
#include <iostream>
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

    Menu::runMainMenu(app);

    if (!Storage::saveAll(app)) {
        Console::printError("Could not save data (Storage not implemented yet?)");
    }
    std::cout << "Goodbye!\n";
    return 0;
}
