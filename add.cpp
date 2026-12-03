#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include"TRANSACTION.h"
#include<cmath>

using namespace std;


class add
{
public:
	int balance = 0;
	string month;
	int id;
	add()
	{
		cout << "enter which account in (MONTH_NAME)YY format: ";
		cin >> month;
		id_track();
		check_balance();
		input();
		update();
	}
	void input()
	{
		int n = 0;
		cout << month << endl;
		id = id + 1;
		border();
		Transaction t1;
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
			if (t1.Tr_Amount > balance and t1.Tr_type == 1)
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
	void write_in_file(Transaction t)
	{
		ofstream data(month + ".txt", ios::app);
		data << t.Tr_ID << ":" << t.Tr_Type << ":" << t.date << ":" << t.Tr_Amount << ":" << t.category << ":" << t.note << "\n";
		data.close();
	}
	void border()
	{
		int i;
		for (i = 0; i < 50; i++)
		{
			cout << "-";
		}
	}
	void id_track()
	{
		string l;
		string ll;
		string s = "";
		id = 0;
		int j;
		int i;
		ifstream data(month + ".txt");
		while (getline(data, l))
		{
			ll = l;
		}
		for (i = 0; ll[i] != ':'; i++)
		{
			s = s + ll[i];
		}
		for (j = s.length(), i =0; j > 0; j--)
		{
			id = id + ((static_cast<int>(s[i]) - 48) * (pow(10,j-1)));
			i++;
		}
		data.close();
	}
	void check_balance()
	{
		ifstream data(month + "base.txt");
		int i = 0;
		int j = 1;
		string l;
		while (i < 3)
		{
			getline(data, l);
			i++;
		}
		for (i = 11; i < l.length();)
		{

			balance = balance+ ((static_cast<int>(l[i]) - 48) * (pow(10, (l.length()-11) - j)));
			i++;		
			j++;
		}
		data.close();
	}
	void update()
	{
		string l;
		ifstream data(month + "base.txt");
		ofstream dupe("dupe.txt");
		int i = 1;
		while (getline(data, l))
		{
			if (i == 3)
			{
				dupe << "available: " << balance << '\n';
			}
			else
			{
				dupe << l << '\n';
			}
			i++;
		}
		data.close();
		dupe.close();
		ofstream dat(month + "base.txt");
		ifstream dup("dupe.txt");
		while (getline(dup, l))
		{
			dat << l << '\n';
		}
		dat.close();
		dup.close();
	}
};
