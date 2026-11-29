//prints results and match count
#include "pipeline.h"//shared porject definition
#include <fstream> //file reading
#include <iostream> // error output
#include <string>// provide dynamically sized strings
#include <cerrno>
#include <cstring>
//stage 3- line generation

void stage3(
    BoundedBuffer<PathRecord>& buffer2, // Input buffer
    BoundedBuffer<LineRecord>& buffer3, // Output buffer
    std::atomic<bool>& hadError         // Shared error flag
)

{
    while(true){
        //repetively retrieve records from buffer 2
        PathRecord record = buffer2.pop();

        //check if the retrieved record is END
        //forward END LineRecord when finished
        if(record.type == RecordType::END){
            LineRecord lrec;
            lrec.type = RecordType::END;
            buffer3.push(lrec);
            break;
        }

        //open each eligible file
        std::ifstream file(record.filename);
        // report file opening errors and continue
        if(!file){
            std::cerr << "Error opening file: " << record.filename << ": " << std::strerror(errno) << '\n';
            hadError = true;
            continue;
        }
        //start line nubmering at 1 for each file
        std::string line;
        size_t lineNumber = 1;
        //read each line suign std::getline()
        //create linerecord contaiing filename, line nubmer and original line text
        while(std::getline(file, line)){
            LineRecord rec;
            rec.type = RecordType::DATA;
            rec.filename = record.filename;
            rec.lineNumber = lineNumber;
            rec.text = line;
            //push linerecord into buffer3
            //increment line nubmer
            buffer3.push(rec);
            lineNumber++;
        }

        //detect and report actual file read errors
        //stream closes file automatically 
        if(file.bad() || !file.eof()){
            std::cerr << "Error while reading file: " << record.filename << ": " << std::strerror(errno) << '\n';
            hadError = true;
        }

    }

}