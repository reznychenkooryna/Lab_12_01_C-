#include <iostream>
#include "file_ops.h"
using namespace std;

int main()
{
    string fname, gname;

    cout << "Enter source file name: ";
    cin >> fname;

    createFile(fname);

    cout << "\nSource file: ";
    printFile(fname);

    cout << "Enter destination file name: ";
    cin >> gname;

    processNegatives(fname, gname);

    cout << "\nResult file: ";
    printFile(gname);

    return 0;
}
