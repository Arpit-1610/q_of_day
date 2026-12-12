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
    cout << to_string(m1.det()) << "\n\n";
    m1.inverse().print();
    cout << "\n";
    m2.adjoint().print();
    return 0;
}