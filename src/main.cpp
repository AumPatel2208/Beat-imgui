#include "app/Application.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Beat::Application app;
    
    if (!app.init()) {
        std::cerr << "Failed to initialize application" << std::endl;
        return 1;
    }
    
    // Open file from command line if provided
    if (argc > 1) {
        app.openDocument(argv[1]);
    }
    
    app.run();
    
    return 0;
}
