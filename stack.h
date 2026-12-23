#pragma once

// declarations
#include <stdexcept>
#include "list.h"

// namespace for stack data structure
namespace structx::stack
{
	
	template <typename t> // using template for dynamic data types
	class Stack // stack implementation
	{

	private:
		// composition (not inheritance because we dont want to enable all linked list features for stack)
		structx::list::LinkedList<t> container;

	public:

		// printing stack
		void printStack() { container.printList(); }
		
		// adding element to the top of the stack
		void push(t element) { container.insert_back(element); }
		
		// popping the top element and returning the element
		t pop()
		{
			if(container.isEmpty()) throw std::logic_error("Stack is empty."); // checking for empty stack
			t popped_element = container.remove_back();
			return popped_element; // returning the captured element
		}
		
		// getting the top element from stack 
		t getTop()
		{
			if(container.isEmpty()) throw std::logic_error("Stack is empty."); // checking for empty list
			t top_element = container.getBack();
			return top_element; // returning the top element
		}

		// checking empty stack 
		bool isEmpty() { return container.isEmpty(); }

		// getting the size of the stack
		int getSize() { return container.getSize(); }

		// clearing the stack
		void clear() { container.clear(); }
	};
}
