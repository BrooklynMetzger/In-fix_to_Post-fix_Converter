/* Custom Stack */
#ifndef STACK_H
#define STACK_H
#include <vector>
#include <ostream>

namespace cop4530 {
    template <typename T>
    class Stack {
        private:
            std::vector<T> container; // stl container
        public:
            Stack(); // default constructor
            ~Stack(); // destructor
            Stack(const Stack<T>&); // copy constructor
            Stack(Stack<T> &&); // move copy constructor
            Stack<T> operator=(const Stack<T>&); // assignment operator overload
            Stack<T> operator=(Stack<T> &&); // move assignment operator overload
            bool empty() const; // returns if container is empty
            void clear(); // clear clears container
            void push(const T& x); // push variable to top of container
            void push(T&& x); // move push
            void pop(); // pop removes top variable
            T& top(); // top returns current top variable
            const T& top() const; // cont reference top
            int size() const; // size returns current size of container
            void print(std::ostream& os, char ofc = ' ') const; // print prints contents of container
    };
    // ostream operator overload
    template <typename T>
        std::ostream& operator<< (std::ostream& os, const Stack<T>& a);
    // == operator overload
    template <typename T>
        bool operator== (const Stack<T>&, const Stack <T>&);
    // != operator overload
    template <typename T>
        bool operator!= (const Stack<T>&, const Stack <T>&);
    // <= operator overload
    template <typename T>
        bool operator<= (const Stack<T>& a, const Stack <T>& b);
#include "stack.hpp"

} // namespace end

#endif //STACK_H