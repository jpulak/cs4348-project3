//shared producer-consumer synchronization
#ifndef BOUNDED_BUFFER_H
#define BOUNDED_BUFFER_H

#include <queue> //store records in FIFO
#include <mutex> //mutual exclusion
#include<condition_variable>// threads wait
#include<cstddef> //for size_t

//template for buffer to store different record types
template <typename T>
class BoundedBuffer
{
    private:

    size_t capacity; //max number of records allowed
    std::queue<T> buffer; //store records in FIFO
    std::mutex mtx; //protect shared buffer
    std::condition_variable notFull;//producer wait here
    std::condition_variable notEmpty; //consumers wait here

    public:
    //constructor recieves the max buffer capacity

    explicit BoundedBuffer(size_t size) : capacity(size)
    {

    }
    //add one record to buffer 

    void push(const T& item){
        //aquire buffer mutex, wait till buffer is not full, then isnert item into queue
        //release mutex and then notify wating consumer
        //aquire the buffer mutex
        std::unique_lock<std::mutex> lock(mtx);
        //wait until the buffer isn't full
        notFull.wait(lock, [this]{
            return buffer.size() < capacity;
        });

        //push item into queue since buffer isn't full
        buffer.push(item);

        //release the lcok
        lock.unlock();
        //notify the consumer
        notEmpty.notify_one();
    }
    //remove and return oldest record
    T pop(){
        //aquire the buffer mutex
        std::unique_lock<std::mutex> lock(mtx);

        //wait until the buffer isn't empty
        notEmpty.wait(lock, [this]{
            return !buffer.empty();
        });

        //retrieve the front record and remove it from the queue
        T item = buffer.front();
        buffer.pop();

        //release mutex
        lock.unlock();

        //notify waiting producer
        notFull.notify_one();

        return item;
    }
};


#endif