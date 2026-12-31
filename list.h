#pragma once
#include <stdexcept>
#include <vector>

namespace structx::list
{
	template <typename m>
	class LinkedList
	{

	private:

		// defining node structure
		struct node
		{
			m data;
			struct node* prev;
			struct node* next;
		};

		// creating a new node by memory allocation
		node* createNode(m element)
		{
			node* newNode = new node;
			newNode->data = element;
			newNode->prev = nullptr;
			newNode->next = nullptr;

			return newNode;
		}

		// defining some important terms
		int size;
		node* head; // head node of list
		node* tail; // tail node of list

	public:

		// defining linked list constructor
		LinkedList()
		{
			size = 0;
			head = nullptr;
			tail = nullptr;
		}

		~LinkedList()
		{
			clear();
		}
		// checking if list is empty
		bool isEmpty()
		{
			if(head == nullptr) return 1;
			return 0;
		}

		// get the size of list
		int getSize() { return size; }

		//  return the first node
		node* getHead() { return head; }

		// return the last node
		node* getTail() { return tail; }

		// return the first node value
		m getFront()
		{
			if(head == nullptr)	std::out_of_range("The list is empty, can't retrieve head.");
			return head->data;
		}

		// return the last node value
		m getBack()
		{
			if(head == nullptr)	std::out_of_range("The list is empty, can't retrieve head.");
			return tail->data;
		}

		// displaying the linked list
		void printList()
		{
			if(isEmpty()) std::cout<<"None"<<std::endl;
			else
			{
				node* temp = head;
				// std::cout<<"NULL<->";
				while(temp != nullptr)
				{
					std::cout<<temp->data<<"\t";
					temp = temp->next;
				}
				std::cout<<std::endl;
				// std::cout<<"NULL"<<std::endl;
			}
		}

		// adding a node at the tail of the list
		void insert_back(m element)
		{
			node* new_node = createNode(element);
			if(isEmpty())
			{
				head = new_node;
				tail = new_node;
			}
			else
			{
				tail->next = new_node;
				new_node->prev = tail;
				tail = new_node;
			}
			size++;
		}

		// adding a node to the head of the list
		void insert_front(m element)
		{
			node* new_node = createNode(element);
			if(isEmpty())
			{
				head = new_node;
				tail = new_node;
			}
			else
			{
				new_node->next = head;
				head->prev = new_node;
				head = new_node;
			}
			size++;
		}

		// inserting node at a specific position
		void insert_at(int position, m element)
		{
			if(position <= size-1 && position >= 0)
			{
				node* new_node = createNode(element);
				if(isEmpty())
				{
					head = new_node;
					tail = new_node;
				}
				else if(position == 0)
				{
					new_node->next = head;
					head->prev = new_node;
					head = new_node;
				}
				else if(position == size-1)
				{
					new_node->next = tail;
					new_node->prev = tail->prev;
					tail->prev->next = new_node;
					tail->prev = new_node;
				}
				else
				{
					node* temp = head;
					for(int i=0; i<position; i++)
					{
						temp = temp->next;
					}
					new_node->next = temp;
					new_node->prev = temp->prev;
					temp->prev->next = new_node;
					temp->prev = new_node;			
				}
				size++;
			}
			else throw std::invalid_argument("Error: position got out of bounds. Allowed bound is (0 to size-1).");
		}

		// deleting a node from tail
		m remove_back()
		{
			if(isEmpty()) throw std::out_of_range("List is empty.");
			else if(head == tail)
			{
				node* temp = head;
				m temp_data = temp->data;
				head = nullptr;
				tail = nullptr;
				delete temp;
				size--;
				return temp_data;
			}
			else
			{
				node* temp = tail;
				tail = temp->prev;
				temp->prev = nullptr;
				tail->next = nullptr;
				m temp_data = temp->data;
				delete temp;
				size--;
				return temp_data;
			}			
		}

		// deleting a node from head
		m remove_front()
		{
			if(isEmpty()) throw std::out_of_range("List is empty.");
			else if(head == tail)
			{
				node* temp = head;
				m temp_data = temp->data;
				head = nullptr;
				tail = nullptr;
				delete temp;
				size--;
				return temp_data;
			}
			else
			{
				node* temp = head;
				head = temp->next;
				temp->next = nullptr;
				head->prev = nullptr;
				m temp_data = temp->data;
				delete temp;
				size--;
				return temp_data;
			}		
			
		}

		// deleting node from a specific position
		m remove_from(int position)
		{
			if(position <= size-1 && position >= 0)
			{
				if(isEmpty()) throw std::out_of_range("List is empty.");
				else if(position == 0)
				{
					m temp_data = remove_front();
					return temp_data;
				}
				else if(position == size-1)
				{
					m temp_data = remove_back();
					return temp_data;
				}
				else
				{
					node* temp = head;
					for(int i=0; i<position; i++) temp = temp->next;
					temp->prev->next = temp->next;
					temp->next->prev = temp->prev;
					temp->next = nullptr;
					temp->prev = nullptr;
					m temp_data = temp->data;
					delete temp;
					size--;
					return temp_data;
				}
			}
			else throw std::invalid_argument("Error: position got out of bounds. Allowed bound is (0 to size-1).");
		}

		// remove the first node with the value 'm'
		void remove(m element)
		{
			if(isEmpty()) return;
			else if(head->data == element) remove_front;
			else if(tail->data == element) remove_back();
			else
			{
				node* curr = head;
				while(curr != nullptr)
				{
					if(curr->data == element)
					{
						node* temp = curr;
						temp->prev->next = temp->next;
						temp->next->prev = temp->prev;
						temp->next = nullptr;
						temp->prev = nullptr;
						delete temp;
						size--;
						return;
					}
					curr = curr->next;
				}
			}
		}

		// remove all nodes contain the value 'm'
		void remove_all(m element)
		{
			if(isEmpty()) return;
			else
			{
				node* curr = head;
				while(curr != nullptr)
				{
					if(curr == head && curr->data == element)
					{
						curr = curr->next;
						remove_front();
					}
					else if(curr == tail && curr->data == element)
					{
						remove_back();
						curr = nullptr;

					}
					else if(curr->data == element)
					{
						node* temp = curr;
						curr = curr->next;
						temp->prev->next = temp->next;
						temp->next->prev = temp->prev;
						temp->next = nullptr;
						temp->prev = nullptr;
						size--;
						delete temp;
					}
					else curr = curr->next;
				}
			}
		}

		// clearing whole list
		void clear()
		{
			if(!isEmpty())
			{
				while(size != 0) remove_back();
			}
		}

		// Accessing node data
		m get(int position)
		{
			if(position >= 0 && position <= size-1)
			{
				if(isEmpty()) throw std::invalid_argument("List is empty.");
				else if(position == 0) return head->data;
				else if(position == size-1)	return tail->data;
				else
				{
					node* curr = head;
					for(int i=0; i<position; i++) curr = curr->next;
					return curr->data;
				}
			}
		}

		// getting a node at a position
		node* getNode(int position)
		{
			if(position >= 0 && position <= size-1)
			{
				if(isEmpty()) return nullptr;
				else if(position == 0) return head;
				else if(position == size-1) return tail;
				else
				{
					node* curr = head;
					for(int i=0; i<position; i++) curr = curr->next;
					return curr;
				}
			}
			else return nullptr;
		}

		// searching for a element
		bool search(m element)
		{
			if(isEmpty()) return 0;
			else
			{
				node* curr = head;
				while(curr != nullptr)
				{
					if(curr->data == element) return 1;
				}
				return 0;
			}
		}

		// finding a node
		node* find(m element)
		{
			if(isEmpty()) return nullptr;
			else
			{
				node* curr = head;
				while(curr != nullptr)
				{
					if(curr->data == element) return curr;
				}
				return nullptr;
			}
		}

		// building a list from a vector
		void buildList(const std::vector<m> arr)
		{
			for(auto i:arr)	insert_back(i);
		}

		// changing node value with new data by passing node itself.
		void alter(node* target_node, m new_element)
		{
			if(target_node == nullptr) return;
			else target_node->data = new_element;
		}

		// changing node value with new data by passing position of the node.
		void update(int position, m new_element)
		{
			if(isEmpty()) return;
			else
			{
				node* curr = head;
				for(int i=0; i<position; i++) curr = curr->next;
				curr->data = new_element;
			}
		}

		// replacing the value of all nodes containing the specified old value with newer value.
		void replace(m old_element, m new_element)
		{
			if(isEmpty()) return;
			else
			{
				node* curr = head;
				while(curr != nullptr)
				{
					if(curr->data == old_element) curr->data = new_element;
					curr = curr->next;
				}
			}
		}

		// reversing a list
		void reverse()	
		{
			if(isEmpty()) return;
			else
			{
				node* prev = nullptr;
				node* curr = head;
				node* next = nullptr;

				while (curr != nullptr)
				{
					next = curr->next;

					curr->next = prev;
					curr->prev = next;

					prev = curr;
					curr = next;
				}
				std::swap(head, tail);
			}
		}

		// bool hasCycle()
		// {
		// 	if(isEmpty()) return 0;
		// 	else if(head == tail) return 0;
		// 	else
		// 	{
		// 		node* first = head;
		// 		node* second = head->next;
		// 		while(first != nullptr || second != nullptr)
		// 		{
		// 			if(first == second) return 1;
		// 			first = first->next;
		// 			second = second->next->next;
		// 		}
		// 		return 0;
		// 	}
		// }
	};
}
