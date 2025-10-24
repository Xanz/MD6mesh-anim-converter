//
// Created by Xanz on 24/10/2025.
//

#include "main.h"
#include <iostream>
#include <string>
#include <fstream>

#include "loader/MD6Model.h"
#include "util/File.h"

int main() {
    std::string input;

    std::cout << "MD6 to MD5 converter, Created by Xanz!" << std::endl;
    std::cout << "Type 'quit' or 'exit' to close the application" << std::endl;
    std::cout << "Enter a filepath of a MD6mesh or MD6anim: ";

    while (true) {
        std::getline(std::cin, input);

        // Check for exit conditions
        if (input == "quit" || input == "exit" || input == "q") {
            std::cout << "exiting..." << std::endl;
            break;
        }

        // Process the filename
        if (!input.empty()) {
            // Example: Check if file exists
            if (File::Exists(input.c_str())) {
                if (input.ends_with(".md6mesh")) {
                    MD6Model::Load(input.c_str());
                    std::cout << "Loaded MD6 model and will output to export directory." << std::endl;
                }
                else if (input.ends_with(".md6anim")) {
                    MD6Model::LoadAnim(input.c_str());
                    std::cout << "Loaded MD6 animation and will output to export directory." << std::endl;
                }
            }
            else {
                std::cout << "File does not exist or cannot be accessed." << std::endl;
            }
        }

        std::cout << "Enter another filename (or 'quit' to exit): ";
    }

    return 0;
}
