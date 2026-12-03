#include<iostream>
#include"TRANSACTION.h"
#include"DATE.h"
#include<fstream>
#include<vector>
#include"startup.cpp"
#include"add.cpp"
#include"display.cpp"

using namespace std;


void main()
{
	string s;
	int n;
	string line;
	ifstream data(R"(C:\Users\Karthik\OneDrive\Desktop\P2database.txt)");
	getline(data, line);
	cout << "1: Create a new months account\n2: add to an existing month\n3: view an existing months account";
	cout << "\nenter 1 to create a new tracker 0 to view and edit old ones: ";
	cin >> n;
	if (n == 1)
	{
		startup s1;
	}
	if (n == 2)
	{
		add d1;

	}
	else
	{
		display d1;
	}
}