#include "../include/RedisServer.h"
#include "../include/RedisDatabase.h"

#include <iostream>
#include <string>
#include <thread>
#include <chrono>

int main(int argc, char* argv[]) {
    int port = 6379;
    if (argc > 1) {
        port = std::stoi(argv[1]);
    }
    RedisServer server(port);
    std::cout << "Starting Redis server on port " << port << "\n";
    
    std::thread persistenceThread([](){
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(300));
            if(!RedisDatabase::getInstance().dump("dump.my_rdb")){
                std::cerr << "Error: Failed to dump database to dump.my_rdb\n";
            }
            else{
                std::cout << "Database dumped to dump.my_rdb successfully.\n";
            }
        }
    });
    persistenceThread.detach();
    
    server.run();
    return 0;
}
