# CS 4348 Project 3: Popelined File Search

## 1. Team infomraiton

Team Number: 21
Student 1: Jana Pulak
Student 2: Cristina Lu

## description
This program implements a simplified grep app using 5 worker threads that are connected by 4 bounded buffers
- stage 1: finds filenames in current directory
- stage 2: filters files based on type, size, UID, GID
- stage 3: reads eligible files and generates line records
- Stage 4: filters lines containing the search string
- stage 5: prints matching lines and final match count

## Compilation
Compile program using Linux system
```
make
```
Makefile uses C++17, pthread, static linking fo C++ and GCC runtime libraries to avoid the compatability issues

remove compiled files
```make clean ```

execution
```./pipegrep buffsize filesize uid gid "string" ```

argumnets
- buffersize- positive integer that represents max number of records in each buffer
- filesize- search files strictlylarger than this value in bytes, use -1 to disable
- uid- required file owner ID, use -1 to disable
- gid- required file group id, use -1 to disable
- string- nonempty, case-sensitive literal substring to search for

example exectuion
```/pipegrep 10 -1 -1 -1 "error"```
program searches the regular files in current working direcotyr. For controlled tesitng, run executable from directory with only the intended input files so that it doesnt search everything


## Synchronization, record types, termination

# Synchronization
all 4 bounded buffers use FIFO queu protected by mutex and two condition variables
- mtx protects access to shared queue
- notFull makes producers wait when buffer is full
- notEmpty makes ocnsumers wait when buffer empty

predicate-based waits makes sure that the conditions are checked agian after a thread wakes up to prevent busy waiting and unsafe queue operations

# buffer record types
- Buffer 1 and 2 contain PathRecord objects, store filename and record type
- Buffer 3 and 4 contain LineRecord objects, store filename, line number, line text, record type

# completion strategy
each record has a RecordType of either DATA or END
Stage 1 sends an END record after completing direcotyr enumeration, each following stage processes its remaining records before having to forward the completion to the next stage
Stage 5 then receives the final END record, prints the total match count, and terminates th eprogram. The main thread joins all 5 workers before exiting

# Error handling
invalid arguments are rejected before worker threads are created
File inspection, opening, reading errors are reported to standard eroor, the progrma stillc ontinues other files when possible
the shared atomic variable hadError records whether an error occurec without introducing a data race
program returns 0 after successful compleiton and non zero status when error occurs
Unrecoverable thread creation failures terminate the program with nonzero status

## Critical sections
critical sections are inside the push() and pop() function of teh bounded buffer class

- push()
The mutex protects the queue while checking teh available cpacity and inserting a record. Prevent simultaneous queue modificaiotn adn prevent producer from exceeding buffer capacity

- pop()
The mutex protects the queue while also checking if the data is available, retrieving front record, removing it. Prevents unsafe access to an empty queue and concurrent modification

Both of the functions release the mutix before notifying another thread, teh condition-variable waits temporarily release the mutex while waiting

File operations, substring matching, and output occurs outside of the buffer critical seciton in order ot minimize blocking, so no thread holds one buffer's mutix while wiating for antoehr buffer

## Performance experiment

# settings
- number of text files- 100
- lines per file- 1000
- total lines- 100,000
- total dataset size- about 4.6mb
- search string - "error"
- file size filer- -1
- UID filter- -1
- GID filter- -1
- environment- csa-linux-1.utdallas.edu
- compiler- gcc 15.3.1
- timing method- use /usr/bin/time, measure wlal clock elapsed time in seconds
- output destination- files outside the searched directory

i used the same dataset and search settings for all 9  runes, each buffer cpaacity was tested 3 times

# results

| Buffer capcity  | Run 1 (s) | Run 2 | Run 3 | Run 4 |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 1.18 | 1.14 | 1.14 | 1.53 |
| 10 | 0.49 | 0.46 | 0.29 | 0.413 |
| 100 | 0.47 | 0.43 | 0.40  | 0.433 |

All 9 runs returned successful exit status - and produced 100,000 matching lines. The outputs were sorted and compared using SHA-256 hashes. All 9 of the hashes were identical which means that the matching records and counts were consistent across all buffer cpacities

Buffer 1 had teh slowest average execution time since the small buffer means more frequent producer consumerwaiting
Buffer 10 had the fastest observed average execution time. When increased to 100, it didnt improve the average perfomrnace.
So this means that increasing the buffer capcity can reduce teh synchronizaiton overhead but hte learger buffer dont alway mean that it willhvae better performance. Thread scheduling and file operatiosn can affect the execution time.

## additional worker?
We could add an aditional woker to stage 3 because when reading files and generating lines, it can be time consuming
multiple stage 3 workers can process different files concurrently, which can potentially improve th performance  though termination woul dneed to be modified because a single END record would only terminate one consumer and each o the stage 3 worker woul dneed its own compleiton record or shared compleiton mechnaishm
Stage 4 shoudl also redieve it final END record only after ALL of teh stage 3 workers finished producing records

## known bugs or limitations
No known functional bugs were seen during correctness testing
Th eprogram is able to search all regular files in teh current direclty including binary files so testing should be performed using the ordinary text files like the assignments specs says
Performacne depends on the data set, buffer capcity, file system, thread scheudling




