/*
 * Objective: Test program for pushing to and popping from a Stack.
 */

#include <iostream>
#include "Stack.hpp"

int main()
{
    Dave::Containers::Stack<int> stack(3); // create a stack with size 3
    stack.Push(10); // push 10 onto the stack
    stack.Push(20); // push 20 onto the stack
    stack.Push(30); // push 30 onto the stack

    std::cout << "Popped: " << stack.Pop() << std::endl; // pop and print the top element
    std::cout << "Popped: " << stack.Pop() << std::endl; // pop and print the top element
    std::cout << "Popped: " << stack.Pop() << std::endl; // pop and print the top element

    try 
    {
        std::cout << "Attempting to pop from an empty stack..." << std::endl;
        stack.Pop(); // attempt to pop from an empty stack
    }
    catch (const Dave::Containers::ArrayException& ex)
    {
        std::cerr << "Exception: " << ex.GetMessage() << std::endl;
    }

    stack.Push(40); // trying to push 40 onto the stack after handling the exception
    std::cout << "Popped: " << stack.Pop() << std::endl; // pop and print the top element after pushing 40

    return 0;
}
