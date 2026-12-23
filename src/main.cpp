#include "../include/RedisServer.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    int port = 6379;
    if (argc > 1) {
        port = std::stoi(argv[1]);
    }
    RedisServer server(port);
    std::cout << "Starting Redis server on port " << port << "\n";
    
    server.run();
    
    return 0;
}
