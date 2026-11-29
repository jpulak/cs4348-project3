//validates command line arguments
#include "pipeline.h" //config and func declaration
#include <limits> // provide numeric range info
#include <sys/types.h> // for uid_t and gid_t
#include <cstdlib>//for validation
#include <cerrno> // errno and ERANGE

// validate command line args
bool parseArguments(
    int argc,//number of args
    char* argv[],//arg values
    Config& config,//validated settings
    std::string& errorMessage //error descripton
)
{
    //check if argc is 6
    if(argc != 6){
        errorMessage ="Error: ./pipegrep buffsize filesize uid gid \"string\" format incorrect.";
        return false;
    }

    //convert the arg values into long long
    char* end;
    errno = 0;

    long long value = std::strtoll(argv[1], &end, 10);

    //chekc if conversion was correct
    if(end == argv[1]){
        errorMessage ="Error conversion failed for buff size.";
        return false;
    }

    if(*end != '\0'){
        errorMessage ="Error not all characters converted for buff size.";
        return false;
    }

    if(errno == ERANGE){
        errorMessage ="Error number outside of valid range for buff size.";
        return false;
    }

    //validte argv[1] as positive buffer capacity
    if(value <= 0){
        errorMessage ="Error buffer size must be nonnegative.";
        return false;
    }

    //check if argv[1] can fit in size_t
    if(static_cast<unsigned long long>(value) > std::numeric_limits<size_t>::max()){
        errorMessage = "Error buffer size is too large.";
        return false;
    }

    //store argv[1] in buffsize
    config.buffsize = static_cast<size_t>(value);

    errno = 0;
    value = std::strtoll(argv[2], &end, 10);
        if(end == argv[2]){
        errorMessage ="Error conversion failed for file size.";
        return false;
    }

    if(*end != '\0'){
        errorMessage ="Error not all characters converted for file size.";
        return false;
    }

    if(errno == ERANGE){
        errorMessage ="Error number outside of valid range for file size.";
        return false;
    }
    //validate argv[2] as -1 or non negative file size
    if(value < -1){
        errorMessage ="Error file size should be -1 or nonnegative.";
        return false;
    }

    //store argv[2] in file size
    config.filesize = value;

    errno = 0;
    value = std::strtoll(argv[3], &end, 10);
    if(end == argv[3]){
        errorMessage ="Error conversion failed for UID.";
        return false;
    }

    if(*end != '\0'){
        errorMessage ="Error not all characters converted for UID.";
        return false;
    }

    if(errno == ERANGE){
        errorMessage ="Error number outside of valid range for UID.";
        return false;
    }

    //validate argv[3] as -1 or valid UID
    if(value < -1){
        errorMessage = "Error the UID should be -1 or positive.";
        return false;
    }

    if( value != -1 && static_cast<unsigned long long>(value) > std::numeric_limits<uid_t>::max()){
        errorMessage = "Error UID is not valid";
        return false;
    }

    //store argv[3] in uid
    config.uid = value;

    errno = 0;
    value = std::strtoll(argv[4], &end, 10);
    if(end == argv[4]){
        errorMessage ="Error conversion failed for GID.";
        return false;
    }

    if(*end != '\0'){
        errorMessage ="Error not all characters converted for GID.";
        return false;
    }

    if(errno == ERANGE){
        errorMessage ="Error number outside of valid range for GID.";
        return false;
    }

    //validate argv[4] as -1 or valid GID
    if(value < -1){
        errorMessage = "Error the GID should be -1 or positive.";
        return false;
    }

    if( value != -1 && static_cast<unsigned long long>(value) > std::numeric_limits<gid_t>::max()){
        errorMessage = "Error GID is not valid";
        return false;
    }

    //store argv[4] in gid
    config.gid = value;

    //check if argv[5] is not empty
    if(std::string(argv[5]).empty()){
        errorMessage = "Error string is empty.";
        return false;
    }

    config.searchText = argv[5];

    return true;
}

