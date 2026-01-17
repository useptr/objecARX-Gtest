#include <iostream>
#include <chrono>
#include <thread>

#include <gept3dar.h>

void myPrint(const AcGePoint3d& pt) {
    std::cout << pt.x << ", " << pt.y << ", " << pt.z << "\n";
}

int main() {
    using namespace std::literals::chrono_literals;
    myPrint(AcGePoint3d{1., 2., 3.} + AcGeVector3d{1., 2., 3.});
#if defined(_MSC_VER)
    std::cout << "msvc\n";
#endif
    std::this_thread::sleep_for(500ms);
}
