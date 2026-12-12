#include "matrix.hpp"
#include <iostream>

int main()
{
    Matrix m1 = Matrix({3, 3},
                       {{1, 2, 3},
                        {3, 1, 2},
                        {4, 1, 2}});
    Matrix m2 = Matrix({3, 3},
                       {{1, 3, 3},
                        {3, 1, 2},
                        {4, 1, 2}});
    cout << to_string((m1*m2)(1,2)) << "\n";
    cout << to_string(m1.det()) << "\n";
    cout << m1.inverse()(3,2);
    return 0;
}