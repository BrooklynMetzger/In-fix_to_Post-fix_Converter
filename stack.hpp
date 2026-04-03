/* Custom Stack*/

// default constructor
template<typename T>
Stack<T>::Stack() { container = std::vector<T>(); }
// destructor
template<typename T>
Stack<T>::~Stack() { clear(); }
// copy constructor
template<typename T>
Stack<T>::Stack(const Stack<T> & rhs) : container(rhs.container) { }
// move copy constructor
template<typename T>
Stack<T>::Stack(Stack<T> && rhs) : container(std::move(rhs.container)) { }
// assignment operator overload
template<typename T>
Stack<T> Stack<T>::operator=(const Stack<T> & rhs) {
    if (this != &rhs) {
        container = rhs.container;
    }
    return *this;
}
// move assignment operator overload
template<typename T>
Stack<T> Stack<T>::operator=(Stack<T> && rhs) {
    if (this != &rhs) {
        container = std::move(rhs.container);
    }
    return *this;
}
// empty returns true if container is empty
template<typename T>
bool Stack<T>::empty() const {
    if (container.empty())
        return true;
    else
        return false;
}
// clear calls underlying containers clear function
template<typename T>
void Stack<T>::clear() { container.clear(); }
// push pushes variable into container
template<typename T>
void Stack<T>::push(const T &x) { container.push_back(x); }
// move version of push
template<typename T>
void Stack<T>::push(T &&x) { container.push_back(std::move(x)); }
// pop removes top variable from container
template<typename T>
void Stack<T>::pop() {
    if(!empty())
        container.pop_back();
}
// top returns current top variable in container
template<typename T>
T & Stack<T>::top() { return container.back(); }
// const reference version of top
template<typename T>
const T & Stack<T>::top() const { return container.back(); }
// size returns underlying containers size function
template<typename T>
int Stack<T>::size() const { return container.size(); }
// print prints all contents of container
template<typename T>
void Stack<T>::print(std::ostream &os, char ofc) const {
    for (int i = 0; i < container.size(); i++) {
        os << container[i];
        if(i < container.size()-1)
            os << ofc;
    }
}
// ostream operator overload calls print function
template<typename T>
std::ostream& operator<<(std::ostream& os, const Stack<T>& a) {
    a.print(os, ' ');
    return os;
}
// == operator overload compares object sizes
template<typename T>
bool operator==(const Stack<T> & a, const Stack<T> & b) {
    if (a.size() == b.size())
        return true;
    else
        return false;
}
// != operator overload
template<typename T>
bool operator!=(const Stack<T> & a, const Stack<T> & b) { return !(a == b); }
// <= operator overload checks if each variable is lesser than each other
template<typename T>
bool operator<=(const Stack<T> & a, const Stack<T> & b) {
    if (a.size() > b.size())
        return false;
    else {
        Stack<T> temp1 = a, temp2 = b;
        while(!temp1.empty()) {
            if(temp1.top() > temp2.top())
                return false;
            else
                temp2.pop();
            temp1.pop();
        }
        return true;
    }
}