#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<filesystem>
#include"TRANSACTION.h"
using namespace std;

class startup
{
public:
	int start;
	int budget;
	int balance;
	int leftover = 0;
	string month;
	vector<string> cat;
	startup()
	{
		int i;
		Base_input();
		write_in_file();
		cout << "do you want to enter log? enter 1 to enter 0 to exit: ";
		cin >> i;
		if (i == 1)
		{
			system("cls");
			input();
		}
		write_in_file();
	}
    void Base_input()
	{
		string s1 = "";
		string s;
		int i;
		cout << "ALL THE BEST FOR YOUR NEW MONTH!!" << endl;
		cout << "ENTER MONTH AND YEAR IN FORMATH (NAME_OF_MONTH)YY: ";
		cin >> month;
		cout << "ENTER THIS MONTHS INCOME: ";
		cin >> balance;
		start = balance;
		cout << endl;
		balance = balance + leftover;
		cout << "TOTAL AVAILABLE MONEY: " << balance;
		cout << endl;
		cout << "ENTER BUDGET: ";
		cin >> budget;
		cout << endl;
		while (budget > balance)
		{
			cout << "CANT AFFORD THIS MONTH ENTER NEW BUDGET: ";
			cin >> budget;
		}
		cout << endl;
		cout << "CATEGORIES OF EXPENSES: ";
		getline(cin >> ws, s);
		for (i = 0; i < s.length(); i++)
		{
			if (s[i] != ',' and i != s.length() - 1)
			{
				s1 = s1 + s[i];
			}
			else if (i == s.length() - 1)
			{
				s1 = s1 + s[i];
				cat.push_back(s1);
			}
			else if (s[i] == ',')
			{
				cat.push_back(s1);
				s1 = "";
				if (s[i + 1] == ' ')
				{
					i++;
				}
			}
		}
		cat.push_back("misc");
	}
	void write_in_file()
	{
		int i;
		ofstream data(month + "base.txt");
		cout << filesystem::absolute(month+"base.txt") << '\n';
		if (data.is_open())
		{
			data << "month: " << month << "\n";
			data << "start: " << start << "\n";
			data << "available: " << balance << "\n";
			data << "budget: " << budget << "\n";
			data << "categories: \n";
			for (i = 0; i < cat.size(); i++)
			{
				data << cat[i] << "\n";
			}

		}
		data.close();
	}
	void write_in_file(Transaction t)
	{
		ofstream data(month + ".txt", ios::app);
		data << t.Tr_ID << ":" << t.Tr_Type << ":" << t.date << ":" << t.Tr_Amount << ":" << t.category << ":" << t.note << "\n";
		data.close();
	}
	void input()
	{
		int n = 0;
		int id = 1;
		Transaction t1;
		cout << month << endl;
		border();
		while (n == 0)
		{
			cout << endl << endl;
			t1.Tr_ID = id;
			cout << "enter Type of transaction (1 for outgoing, 2 for incoming): ";
			cin >> t1.Tr_Type;
			cout << "enter date in DD-MM-YY format: ";
			cin >> t1.date;
			cout << "enter Transaction amount: ";
			cin >> t1.Tr_Amount;
			if (t1.Tr_Amount > balance and t1.Tr_Type== 1)
			{
				cout << "\nALERT: NOT ENOUGH BALANCE: RE ENTER DATA\n";
				continue;
			}
			cout << "enter category: ";
			cin >> t1.category;
			cout << "enter note if any: ";
			cin >> t1.note;
			id++;
			write_in_file(t1);
			cout << "enter 0 to keep adding 1 to exit: ";
			cin >> n;
			border();
			if (t1.Tr_Type == 1)
			{
				balance = balance - t1.Tr_Amount;
			}
			else
			{
				balance = balance + t1.Tr_Amount;
			}
			id++;
		}
	}
	void border()
	{
		int i;
		for (i = 0; i < 50; i++)
		{
			cout << "-";
		}
	}
};
