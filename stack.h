#pragma once

#include <stdexcept>
#include "list.h"
// declarations
namespace structx::stack
{
	template <typename t>
	class Stack
	{

	private:

		structx::list::LinkedList<t> container;

	public:

		void printStack() { container.printList(); }

		void push(t element) { container.insert_back(element); }

		t pop()
		{
			if(container.isEmpty()) throw std::logic_error("Stack is empty.");
			t popped_element = container.remove_back();
			return popped_element;
		}

		t getTop()
		{
			if(container.isEmpty()) throw std::logic_error("Stack is empty.");
			t top_element = container.getBack();
			return top_element;
		}

		bool isEmpty() { return container.isEmpty(); }

		int getSize() { return container.getSize(); }

		void clear() { container.clear(); }
	};
}
