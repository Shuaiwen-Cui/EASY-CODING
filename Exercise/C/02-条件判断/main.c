// #include <stdio.h>

// int main(void)
// {
//     float temp;

//     printf("please input temperature: ");

//     if(scanf("%f",&temp) != 1)
//     {
//         printf("Wrong input!\n");
//     }
    
//     if (temp <= 5)
//     {
//         printf("Cold!\n");
//     }
//     else
//     {
//         printf("Mild!\n");
//     }

//     return 0;



// }

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("please input a temperature: \n");
        return 1;
    }

    float temp = atof(argv[1]);

    if (temp <= 5)
    {
        printf("Cold!");
    }
    else
    {
        printf("Mild");
    }

    return 0;
}