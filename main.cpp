// create buffers and threads, join threads, return exit status
#include <iostream>//error output
#include <thread> //std::thread
#include <atomic> //atomic vars
#include <functional> //std::ref
#include <cstdlib>//exit status constants
#include <system_error>//system error for failure of thread creation
#include "pipeline.h" //shared project defitions

//program entry

int main(int argc, char* argv[]){

    Config config;//store command line setting
    std::string errorMessage; //store argument errors
    //validate args before creating the threads

    if(!parseArguments(argc, argv, config, errorMessage))//validate all 5 required arguments before starting the workers
    {
        std::cerr<< errorMessage<<'\n';//print error
        return EXIT_FAILURE;//return the non zero fail status
    }

    //shared flag if eror occured
    std::atomic<bool> hadError(false);
    //buffer 1 connect stage 1 to stage 2
    BoundedBuffer<PathRecord> buffer1(config.buffsize);
    //buffer 2 connect stage 2 to stage 3
    BoundedBuffer<PathRecord> buffer2(config.buffsize);
    //buffer 3 connect stage 3 to stage 4
    BoundedBuffer<LineRecord> buffer3(config.buffsize);
    //buffer 4 connect stage 4 to stage 5
    BoundedBuffer<LineRecord> buffer4(config.buffsize);

    std::thread worker1;//run stage1
    std::thread worker2;//run stage 2
    std::thread worker3;//run stage 3
    std::thread worker4;//run stage 4
    std::thread worker5;// run stage 5

    //create all 5 requried worker threads
    try 
    {
        worker1= std::thread(stage1,std::ref(buffer1), std::ref(hadError));//stage 1 finds candiate filenames and send to buffer1
        worker2= std::thread(stage2,std::ref(buffer1),std::ref(buffer2),std::cref(config),std::ref(hadError));// stage 2 filtersf iels and sends accepted paths to buffer 2
        worker3= std::thread(stage3,std::ref(buffer2), std::ref(buffer3), std::ref(hadError));//stage 3 reads the files and sends line records to buffer 3
        worker4=std::thread(stage4,std::ref(buffer3),std::ref(buffer4),std::cref(config));//stage 4 keeps tha matching lines and send to buffer 4
        worker5=std::thread(stage5,std::ref(buffer4));//stage5 prints matchign lines and final count
    }
    
    catch(const std::system_error& error){//handle failure that might happen when creating any worker thread{
    std::cerr<<"error, couldn't create worker thread: "<<error.what()<<std::endl;//report the unrecoverable thread rror n flush standard error
    std::_Exit(EXIT_FAILURE);// terminate so that the already started worker can't block during cleanup
}

worker1.join();//wait for stage1 to finish
worker2.join();//wait for stage2 to finish
worker3.join(); //wait for stage 3 to finish
worker4.join(); //wiat for stage4 to finsih
worker5.join();//wait for stage5 to finish

return hadError.load()?EXIT_FAILURE:EXIT_SUCCESS; //if worker reproted any error, return non zero, or else return success
}