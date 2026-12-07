/*
 * Objective: Test program for the Stack template class, including handling of stack full and empty exceptions.
 * Changes:
 * - Added try-catch blocks to handle stack full and empty exceptions.
 * - Tested pushing onto a full stack and popping from an empty stack.
 */

#include <iostream>
#include "Stack.hpp"
#include "StackException.hpp"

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
    catch (const Dave::Containers::StackException& ex)
    {
        std::cerr << "Exception: " << ex.GetMessage() << std::endl;
    }

    stack.Push(40); // trying to push 40 onto the stack after handling the exception
    std::cout << "Popped: " << stack.Pop() << std::endl; // pop and print the top element after pushing 40

    stack.Push(50); // push another element to fill the stack before attempting to push 80
    stack.Push(60); // push another element to fill the stack before attempting to push 80
    stack.Push(70); // push another element to fill the stack before attempting to push 80

    try
    {
        std::cout << "Attempting to push onto a full stack..." << std::endl;
        stack.Push(80); // attempt to push onto a full stack
    }
    catch (const Dave::Containers::StackException& ex)
    {
        std::cerr << "Exception: " << ex.GetMessage() << std::endl;
    }

    return 0;
}
