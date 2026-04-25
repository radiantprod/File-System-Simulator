/*
    Author: Aaron Rodriguez
    Date: 2/20/26
    Description: User Processes
*/

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <fstream>
#include <cstdio>
#include "FileSystem.h"


//integer parser
int toInt(const char* s) {
    int value = 0;
    int i = 0;

    while (s[i] >= '0' && s[i] <= '9') {
        value = value * 10 + (s[i] - '0');
        i++;
    }

    return value;
}



int main(int argc, char* argv[]) {
    int size = -1;
    std::string loadFile = "";

    //handle users command line argument
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-s") {
            if (i + 1 < argc) {
                size = toInt(argv[++i]);
            } else {
                std::cout << "Error: -s requires size\n";
                return 1;
            }
        }

        else if (std::string(argv[i]) == "-f") {
            if (i + 1 < argc) {
                loadFile = argv[++i];
            } else {
                std::cout << "Error: -f requires filename\n";
                return 1;
            }
        }
    }

    if (size <= 0) {
        std::cout << "Incorrect number of arguments\n";
        std::cout << "Usage: ./exe -s SIZE [-f  FILE]\n";
        return 1;

    }

    FileManager fm(size);

    //load file if provided
    if (loadFile != "") {
        std::ifstream fin(loadFile);

        if (!fin.is_open()) {
            std::cout << "Error: could not open file\n";
            return 1;
        }

        std::string line;

        while (std::getline(fin, line)) { 

            //split filename and contents of file
            int colonPos = -1;
            for (size_t i = 0; i < line.size(); i++) {
                if (line[i] == ':') {
                    colonPos = i;
                    break;
                }
            }

            if (colonPos == -1) continue;

            std::string name = line.substr(0, colonPos);
            std::string contents = line.substr(colonPos + 1);

            fm.addFile(name, contents);
        }

        fin.close();
    }
    


////////////////////////////////////////////////////////
    //USER INTERFACE
    int choice = -1;

    while (true) {

        
        
        std::cout << "Menu:\n";
        std::cout << "1 - Show files on hard drive\n";
        std::cout << "2 - Add a file\n";
        std::cout << "3 - Delete a file\n";
        std::cout << "4 - Output a file\n";
        std::cout << "0 - Exit simulation\n";


        //handle input and get rid of leftover chars
        std::string line;
        if (!std::getline(std::cin, line)) break;

        if (line == "") continue; //fixes menu printing twice

        choice = std::stoi(line); 

         if (choice == 0) {
            break;
        }

        

                //OPTION IMPLEMENTATIONS
///////////////////////////////////
        //secret options
        //111 (dump names)
            if (choice == 111) {
            std::ofstream fout("dump.names");

            if (!fout.is_open()) {
                std::cout << "Error: Could not create dump.names\n";
            }
            else {      //using <iomanip>
                fout << "Filename                                          size\n";

                //using ofstream
                auto names = fm.getFileNames();

                for (size_t i = 0; i < names.size(); i++) {
                    std::string name = names[i];
                    std::string contents = fm.readFile(name);
                    int size = contents.size();

                    fout <<std::left <<std::setw(40) << name
                        << std::right << std::setw(10) << size << " blk\n";
                }

                fout.close();
                std::cout << "Output written to dump.names\n";
            }

            continue;
        }

        //999 (dumps content of hard drive to dump.hd)
        else if (choice == 999) {
            std::ofstream fout("dump.hd");

            if (!fout.is_open()) {
                std::cout << "Error: Could not create dump.hd\n";
            } else {
                //write every char from simulated hard drive
                for (int i = 0; i < fm.getHardDriveSize(); i++) {
                    fout << fm.getHDChar(i);
                }

                fout.close();

                std::cout << "Hard drive dumped to dump.hd\n";
            }
            continue;
        }



        //show files
        if (choice == 1) {  
            auto names = fm.getFileNames();

            std::cout << "Filename                                          size\n";

            for (size_t i = 0; i < names.size(); i++) { //use size_t to fix type error
                std::string name = names[i];
                std::string contents = fm.readFile(name);
                int size = contents.size();

                printf("%-40s %10d blk\n", name.c_str(), size);
            }

        }

        //add a file 
        else if (choice == 2) {
            std::string name, contents;

            std::cout << "Enter filename: ";
            if (!std::getline(std::cin, name)) {
                break;
            }

            std::cout << "Enter content string: ";
            if (!std::getline(std::cin, contents)) {
                break;
            }

            fm.addFile(name, contents);
            std::cout << "File added.\n";
            
        }

        //delete a file
        else if (choice == 3) {
            std::string name;
            std::cout << "Enter filename: ";
            if (!std::getline(std::cin, name)) {
                break;
            }

            fm.deleteFile(name);
            std::cout << "File deleted.\n";
        }
        
        //show 1 File
        else if (choice == 4) {
            std::string name;

            std::cout << "Enter filename: ";
            if (!std::getline(std::cin, name)) {
                break;
            }

            std::string data = fm.readFile(name);

            if (data == "") {
                std::cout << "File not found.\n";
            }
            else {
                std::cout << std::left << std::setw(30) << "Filename"
                    << std::right << "Contents\n";

                std::cout << std::left << std::setw(30) << name
                    << std::right << data << "\n";
            }
        }

        //Exit
        else if (choice == 0) {
            break;
        }

        

        else {
            std::cout << "Invalid choice.\n";
        }

        
    }
}




