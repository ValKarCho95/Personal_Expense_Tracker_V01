#pragma once
#include<iostream>
#include<string>
#include"DATE.h"

using namespace std;

class Transaction
{
public:
	int Tr_Type;
	int Tr_ID;
	int Tr_Amount;
	string date;
	string note;
	string category;
};