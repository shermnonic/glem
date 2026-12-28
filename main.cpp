#include <iostream>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

int main(int argc, char** argv)
{
    std::cout << "Hello, foobar!" << std::endl;
    return 0;
}