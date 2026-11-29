//acquires filenames
#include "pipeline.h"//shared project definitoin
#include <dirent.h> //directory operation
#include <iostream> //error output
#include <cerrno>//error info
#include <cstring>//error descripton

//stage 1- filename acquisition
void stage1(BoundedBuffer<PathRecord>& buffer1, std::atomic<bool>& hadError)
{
    //open the current working directory with opendir(".")
    DIR* directory =opendir(".");
    //check if the opening failed
    if (directory==nullptr){
        std::cerr<<"Error in opening the directory: "<<std::strerror(errno)<<'\n';//error message
        hadError.store(true);//store that error had happened
    }
    else{
        //read directory using readdir()
        while(true){//continue if open successful
        errno=0;//need to reset errno before reading the next entry
        struct dirent* entry=readdir(directory); //retrieve the next directory entry
        if(entry==nullptr){
            if(errno!=0){
                std::cerr<<"Error reading directory: " <<std::strerror(errno)<<'\n';//record hadError
                hadError.store(true);//record error happen
            }
            break;//stop reading directory entires
        }
        std::string filename= entry->d_name;//store the current filename
        //skip '.' and '..' directory entires, current and parent
        if (filename=="." || filename==".."){
            continue; //move to the next directory entry
        }
        PathRecord record;//create a path record
        record.type= RecordType:: DATA;//identify the record as a noraml data
        record.filename="./"+filename;//create teh required relative path
        buffer1.push(record);//send the path record to stage 2
    }
    //close direcotyr and check for failure
    if(closedir(directory)!=0){
        std::cerr<<"error when closing directory: "<<std::strerror(errno)<<'\n';//report error
        hadError.store(true);//record error happen
    }
}
    PathRecord endRecord;//create completion record
    endRecord.type=RecordType::END;//show that nore more filenes will arrive
    buffer1.push(endRecord);//then notify stage 2 that stage 1 has finished
}