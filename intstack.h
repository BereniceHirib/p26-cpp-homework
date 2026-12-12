#include <iostream>

<<<<<<< HEAD
// vr: c'est très bien

struct Intstack{
=======
class IntStack
{
    friend void copine();

private:
>>>>>>> 7cfa872 (code operator= complété)
    int size;
    int top;
    int *stack;

public:
    IntStack(int size) : size(size),
                         top(0),
                         stack(new int[size]) {}

    void operator=(const IntStack &rs)
    {
        // this existe (il a donc un tableau de int)
        // rs existe aussi
        if (this!=&rs)
        {
            delete[] stack ;
            top=top.rs;
            size=size.rs;
            stack = new int[rs.size];
            for (int i = 0; i < top; ++i)
        {
            stack[i] = rs.stack[i];
        }

        }
    }

    IntStack(const IntStack &rs) : size(rs.size),
                                   top(rs.top),
                                   stack(new int[size])
    {
        size;
        this->size;
        rs.size;
        for (int i = 0; i < top; ++i)
        {
            stack[i] = rs.stack[i];
        }
    }

    ~IntStack()
    {
        delete[] stack;
    }

    void push(int e);

    int pop()
    {
        top = top - 1;
        return stack[top];
    }
    bool is_empty()
    {
        return top == 0;
    }

    bool is_full()
    {
        return top == size;
    }

    void print()
    {
        std::cout << "[ ";
        for (int i = 0; i < top; i++)
        {
            std::cout << stack[i] << ' ';
        }
        std::cout << "[" << std::endl;
    }
};

inline void IntStack::push(int e)
{
    stack[top] = e;
    top = top + 1;
}
