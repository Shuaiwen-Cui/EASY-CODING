// 02 条件判断
// 教程：../../../DOC/docs/cpp/conditions.md

// #include <iostream>

// int main() {
    
//     float temp;

//     std::cout << "Please input the temperature (C): ";
//     std::cin >> temp;

//     if(temp >= 30)
//     {
//         std::cout << "Hot\n";
//     }
//     else
//     {
//         std::cout << "Cold\n";
//     }

//     return 0;
// }

#include <iostream>
#include <sstream>

int main(int argc, char *argv[]) 
{
    if(argc != 2)
    {
        std::cout << "Wrong parameter!\n";
        return 1;
    }   

    std::istringstream input(argv[1]);

    float temp;
    char extra;

    if(!(input >> temp) || (input >> extra))
    {
        std::cerr << "Temperature wrong.\n";
    }

    if (temp >= 30)
    {
        std::cout<<"Hot\n";
    }
    else
    {
        std::cout<<"Cold\n";
    }


    return 0;
}

