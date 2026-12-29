// 01 变量与赋值
// 教程：../../../DOC/docs/cpp/variables.md

#include <iostream>
#include <iomanip>

int main() {

    float temp = 16;
    
    std::cout << "original temperature is :" << std::fixed << std::setprecision(2) << temp << " C" << "\n";

    temp = temp - 5;

    std::printf("current temperature is : %.2f C \n", temp);

    temp = temp - 3;

    std::cout << "new temperature is : " << std::fixed << std::setprecision(2) << temp << " C" << std::endl;

    return 0;
}
