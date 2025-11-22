#include "file_ops.h"
#include <iostream>
#include <fstream>
using namespace std;

void createFile(const string& fname)
{
    ofstream fout(fname, ios::binary);
    if (!fout)
    {
        cout << "Cannot open file: " << fname << endl;
        return;
    }

    int x;
    char cont;

    do {
        cout << "Enter number: ";
        cin >> x;

        fout.write(reinterpret_cast<char*>(&x), sizeof(int));

        cout << "Continue? (y/n): ";
        cin >> cont;

    } while (cont == 'y' || cont == 'Y');
}

void printFile(const string& fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Cannot open file: " << fname << endl;
        return;
    }

    cout << "\nFile content (" << fname << "):\n";

    int x;
    while (fin.read(reinterpret_cast<char*>(&x), sizeof(int)))
    {
        cout << x << endl;
    }

    cout << endl;
}

void processNegatives(const string& src, const string& dst)
{
    ifstream fin(src, ios::binary);
    if (!fin)
    {
        cout << "Cannot open source file: " << src << endl;
        return;
    }

    ofstream fout(dst, ios::binary);
    if (!fout)
    {
        cout << "Cannot open destination file: " << dst << endl;
        return;
    }

    int x;
    int sum = 0;

    // „итаЇмо т≥льки по одному числу з файлу
    while (fin.read(reinterpret_cast<char*>(&x), sizeof(int)))
    {
        if (x < 0)
        {
            sum += x;
            fout.write(reinterpret_cast<char*>(&sum), sizeof(int));
        }
    }
}
