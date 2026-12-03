#pragma once
#include<iostream>
#include<string>
using namespace std;

class Date
{
public:
	int day;
	int month;
	int year;
	Date(string s)
	{
		day = ((static_cast<int>(s[0]) - 48) * 10) + (static_cast<int>(s[1]) - 48);
		month = ((static_cast<int>(s[3]) - 48) * 10) + (static_cast<int>(s[4]) - 48);
		year = ((static_cast<int>(s[6]) - 48) * 10) + (static_cast<int>(s[7]) - 48);
	}
};