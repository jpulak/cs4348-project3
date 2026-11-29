//filters matching lines

#include "pipeline.h"//shared project definition
#include <string>//string searching 

//stage 4- line filetring
//input, output,search stage 4 start
void stage4(BoundedBuffer<LineRecord>& buffer3,BoundedBuffer<LineRecord>& buffer4,const Config& config)
{
    //continue processing the records until END record arrives
    while(true){
        LineRecord record=buffer3.pop();//get the next line record from buffer 3
        //check stage3 if it finished sending the lines
        if(record.type ==RecordType::END){
            buffer4.push(record);//forward the END record to stage 5
            break;//stop processing records
        }
        //check if the line contains the search string
        if(record.text.find(config.searchText)!=std::string::npos){
            buffer4.push(record);//send the complete matching line record to buffer4
        }
    }
}//send stage 4