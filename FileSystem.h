/*
    Author: Aaron Rodriguez
    Date: 2/17/26
    Description: File system header
*/


//declarations for File and FileManager class 

#pragma once
#ifndef FILESYSTEM_HPP
#define FILESYSTEM_HPP

#include "LinkedList.hpp"
#include "Queue.hpp"
#include <vector>
#include <string>


//file class
class File {
    private:
        char filename[50]; //fixed buffer size
        SinglyLinkedList<int> contents; //block indexes


    public:
        File(const char* name);

        const char* getFileName() const;

        void addBlock(int index);

        int fileSize() const;

        int* getFileBlocks() const;
    
};

//file manager class
class FileManager {
    private:
        char* hardDrive;
        int driveSize;

        Queue<int> blocksAvailable;
        SinglyLinkedList<File*> files;

    public:

        FileManager(int size);
        ~FileManager();

        void addFile(const std::string& name, const std::string& contents);
        void deleteFile(const std::string& name);
        std::string readFile(const std::string& name);
        std::vector<std::string> getFileNames();
        File* findFileByName(const std::string& name);

        int getHardDriveSize() const { return driveSize; }
        char getHDChar(int index) const { return hardDrive[index]; }
};


#endif
