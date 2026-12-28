#include <iostream>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

int main(int argc, char** argv)
{
    std::cout << "Hello! Now with with SDL2 dependency." << std::endl;
    return 0;
}