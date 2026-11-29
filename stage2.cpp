//filters files
#include "pipeline.h"// shared project definitions
#include <sys/stat.h>//lstat and file metadata
#include <iostream> //error output
#include <cerrno>//error info
#include <cstring>//error description

//stage 2- file filtering

void stage2(
    BoundedBuffer<PathRecord>& buffer1,//input buffer
    BoundedBuffer<PathRecord>& buffer2,//output buffer
    const Config& config,//filer fitler settings
    std::atomic<bool>& hadError//shared error flag
)
{
    
    //repetivly retrive the records from buffer1
    while(true){
        PathRecord record = buffer1.pop();
        //check if the retrieved record is END
        if(record.type == RecordType::END){
            buffer2.push(record);
            break;
        }
        //ptherwse forward END to buffer 2 when tis finished

        struct stat fileDesc;
        //retrieve file metadata using lstat()
        //reprot lstat error and continue processing
        if(lstat(record.filename.c_str(), &fileDesc) == -1){
            std::cerr << "Error lstat " << record.filename << ": " << std::strerror(errno) << '\n';
            hadError = true;
            continue;
        }
        //skip files that are not regular files
        if(!S_ISREG(fileDesc.st_mode)){
            continue;
        }
        //apply the file size fitler, apply UID filter, GID filer if enables
        //forward eligible files to buffer 2
        if(config.filesize != -1 && fileDesc.st_size <= config.filesize){
            continue;
        }

        if(config.uid != -1 && fileDesc.st_uid != static_cast<uid_t>(config.uid)){
            continue;
        }

        if(config.gid != -1 && fileDesc.st_gid != static_cast<gid_t>(config.gid)){
            continue;
        }

        buffer2.push(record);

    }

}