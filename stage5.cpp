//print resutl and match count
#include "pipeline.h" //shared project definition
#include <iostream>//standard output
#include <cstddef>//size_t

//stage 5- output /input buffer

void stage5(BoundedBuffer<LineRecord>& buffer4)
{
    size_t matchCount= 0;//stores the toal nubmer of matching lines
    //continue the processing of records until END comes
    while(true){
        LineRecord record=buffer4.pop();//gets the next matching line from buffer4
        //check if stage4  finished sending records
        if(record.type==RecordType::END){
            break;//stop processing records
        }
        std::cout<<record.filename<<"("<<record.lineNumber<<"): "<<record.text<<'\n';//print matching line accordingly
        matchCount++;//increase the total match count by one
    }

    std::cout<< "***** You found "<<matchCount<<" matches *****"<<'\n';
}

/*
output format
./filename(line_number): line text
***** You found N matches *****
*/