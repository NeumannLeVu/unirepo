#include <iostream>
using namespace std;

void foo(const char * &a)
{
    a+=2;
}

void bar(const char *& a)
{
    a++;
    foo(a);
    a++;
}

class A
{
    public:
        A()
}

class fo
{
    private:
        A*m_A = new (0);
};

int main ()
{
    const char *x = "JAVA_HAHAHAHA";
    const char * &y = x;
    bar (y);
    cout << x;
    fo haha;
}