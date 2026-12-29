#pragma once

// declarations
#include <stdexcept>
#include "list.h"

namespace structx::queue // namespace for queue data structure
{
    template <typename t> // using template for dynamic data types
    class Queue // queue implementation
    {

    private:
        // composition (not inheritance because we dont want to enable all linked list features for stack)
        structx::list::LinkedList<t> container; 
        
    public:

        void printQueue() { container.printList(); } // printing queue 

        void enqueue(t element) { container.insert_back(element); } // enqueue a element into queue at back

        t dequeue() // dequeue a element from front from queue
        {
            if(container.isEmpty()) throw std::logic_error("Queue is empty."); // checking for empty queue
            t dequeued_element = container.remove_back();
            return dequeued_element; // returning the dequeued element
        }

        t getFront() // getting the front element of the queue
        {
            if(container.isEmpty()) throw std::logic_error("Queue is empty."); // checking for empty queue
            return container.getFront(); // returning the front element
        }

        t getRear() // getting the back element of the queue
        {
            if(container.isEmpty()) throw std::logic_error("Queue is empty."); // checking for empty queue
            return container.getBack(); // returning the rear element
        }

        bool isEmpty() { return container.isEmpty(); } // checking for empty queue

        int getSize() { return container.getSize(); } // getting the size fo the queue

        void clear() { container.clear(); } // clearing the queue

    };
}