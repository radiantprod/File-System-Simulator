/*
    Author: Aaron Rodriguez
    Date: 2/17/26
    Description: File System logic
*/

#include "FileSystem.h"
#include <stdexcept>



//FILE CLASS IMPLEMENTATIONS


//constructor

File::File(const char* name) {
    int i = 0;


    while (name[i] != '\0' && i < 49) { //manual string copying 
        filename[i] = name[i];
        i++;
    }

    filename[i] = '\0';
    
}

//returns name of file
const char* File::getFileName() const {
    return filename;
}

//adds index to the linked list
void File::addBlock(int index) {
    contents.addToTail(index);
}

//returns size of file
int File::fileSize() const {
    return contents.getLength();
}

//returns indexes that make up the file in a dynamically allocated array
int* File::getFileBlocks() const {
    int n = contents.getLength();
    int* arr = new int[n];

    Node<int>* walk = contents.getFront();
    for (int i = 0; i < n; i++) {
        arr[i] = walk ->getData();
        walk = walk->getNext();
    }

    return arr;
}

//FILE MANAGER CLASS IMPLEMENTATIONS

//constructor
FileManager::FileManager(int size) {
    driveSize = size;
    hardDrive = new char[size];

    // initialize all blocks to '\0'
    for (int i = 0; i < size; i++) {
        hardDrive[i] = '\0';
        blocksAvailable.enqueue(i); //ensure blocks start free
    }
}

//destructor
FileManager::~FileManager() {
    delete[] hardDrive;
}

//adds new file to hard drive and list
void FileManager::addFile(const std::string& name, const std::string& contents) {
    File* newFile = new File(name.c_str());

    //write on hard drive
    for (int i = 0; i < (int)contents.size(); i++) {

        if (blocksAvailable.isEmpty()) {
            throw std::runtime_error("Hard drive full");
        }

            int block = blocksAvailable.dequeue();
            hardDrive[block] = contents[i];
            newFile->addBlock(block);

        }

        files.addToTail(newFile);
    
}

//deletes a file and writes '/0' in the array
void FileManager::deleteFile(const std::string& name) {
    Node<File*>* walk = files.getFront();

    while (walk != nullptr) {

            File* f = walk->getData();
            const char* fname = f->getFileName();
            int i = 0;
            bool match = true;


            //compare characters
            while (fname[i] != '\0' && name[i] != '\0') {
                if (fname[i] != name[i]) {
                    match = false;
                    break;
                }
                i++;
            }

            if (fname[i] != '\0' || name[i] != '\0') {
                match = false;
            }

            if (match) {

            int* blocks = f->getFileBlocks();
            int n = f->fileSize();

            //free blocks
            for (int i = 0; i < n; i++) {
                int index = blocks[i];
                hardDrive[index] = '\0';
                blocksAvailable.enqueue(index);
            }

            delete[] blocks;

            //remove from list
            files.remove(f);
            delete f;
            return;
        }

        walk = walk->getNext();
    }
    
}

//look up file and return its contents
std::string FileManager::readFile(const std::string& name) {
    File* f = findFileByName(name);
    if (!f) return "";

    int n = f->fileSize();
    int* blocks = f->getFileBlocks();

    std::string output;
    output.reserve(n);

    for (int i = 0; i < n; i++) {
        output.push_back(hardDrive[blocks[i]]);
    }


    delete[] blocks;
    return output;
}

//return all file names as vector
std::vector<std::string> FileManager::getFileNames() {
    std::vector<std::string> names;

    Node<File*>* walk = files.getFront();
    while (walk != nullptr) {
        names.push_back(walk->getData()->getFileName());
        walk = walk->getNext();
    }

    return names;
}

//search for file object and return file or its pointer
File* FileManager::findFileByName(const std::string& name) {
    Node<File*>* walk = files.getFront();

    while (walk != nullptr) {
        File* f = walk->getData();
        const char* fname = f->getFileName();

        int i = 0; //compare string manually
        bool match = true;

        while (fname[i] != '\0' && name[i] != '\0') {
            if (fname[i] != name[i]) {
                match = false;
                break;
            }
            i++;
        }

            if (fname[i] != '\0' || name[i] != '\0')
                match = false;
            if (match) 
                return f;
            

            walk = walk->getNext();
        
    }
        return nullptr;
    
}

