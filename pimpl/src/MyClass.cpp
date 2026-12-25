#include "MyClass.h"
import std;

class MyClass::MyClass_p {
  public:
    MyClass_p(int x) {
        m_x = x;
    }

    void fn() const {
        std::cout << "Ahoy = " << std::to_string(m_x) << "\n";
    }

  private:
    int m_x;
};

MyClass::MyClass(int x) {
    d = new MyClass_p(x);
}

void MyClass::fn() {
    d->fn();
}
