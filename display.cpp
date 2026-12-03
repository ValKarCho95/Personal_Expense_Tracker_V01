#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include <map>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <stdexcept>
using namespace std;


class display
{
public:
	string month;
	vector <string> cat;
	display()
	{
		cout << "enter which account in (MONTH_NAME)YY format: ";
		cin >> month;
		basep();
		ent();
		summary();
	}
	void basep()
	{
		string l;
		ifstream data(month + "base.txt");
		system("cls");
		int i = 1;
		while (i<=5)
		{
			getline(data, l);
			cout << l << endl;
			i++;
		}
		i = 1;
		while (getline(data, l))
		{
			cout << i << ") " << l << endl;
			cat.push_back(l);
			i++;
		}
		border();
		cout << endl;
		data.close();
	}
	void ent()
	{
		ifstream data(month+".txt");
		string l;
		string s = "";
		int i;
		while (getline(data, l))
		{
			i = 0;
			for (i = 0; l[i] != ':'; i++)
			{
				s = s + l[i];
			}
			cout << "ID      : " << s << endl;
			i++;
			s = "";
			while (l[i] != ':')
			{
				s = s + l[i];
				i++;
			}
			if (s == "1")
			{
				cout << "TYPE    : OUTGOING" << endl;
			}
			else
			{
				cout << "TYPE    : INCOMING" << endl;
			}
			i++;
			s = "";
			while (l[i] != ':')
			{
				s = s + l[i];
				i++;
			}
			cout << "DATE    : " << s << endl;
			i++;
			s = "";
			while (l[i] != ':')
			{
				s = s + l[i];
				i++;
			}
			cout << "AMOUNT    : " << s << endl;
			i++;
			s = "";
			while (l[i] != ':')
			{
				s = s + l[i];
				i++;
			}
			cout << "CATEGORY    : " << s << endl;
			i++;
			s = "";
			while (i < l.length())
			{
				s = s + l[i];
				i++;
			}
			border();
			cout << endl;
			
			s = "";
		}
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
	void summary()
	{
		ifstream data(month + ".txt");

		if (!data.is_open()) {
			cout << "Could not open transaction file.\n";
			return;
		}

		const string outgoingType = "1";

		map<string, double> spent;

		for (const string& category : cat) {
			spent[category] = 0;
		}

		spent["misc"] = 0;

		double totalSpent = 0;
		int skipped = 0;
		string line;

		while (getline(data, line)) {
			// Ignore empty lines and lines containing only whitespace.
			if (line.find_first_not_of(" \t\r") == string::npos) {
				continue;
			}

			istringstream record(line);
			string id, type, date, amountText, category;

			if (!getline(record, id, ':') ||
				!getline(record, type, ':') ||
				!getline(record, date, ':') ||
				!getline(record, amountText, ':') ||
				!getline(record, category, ':')) {
				skipped++;
				continue;
			}

			if (type != outgoingType) {
				continue;
			}

			double amount;

			try {
				size_t used;
				amount = stod(amountText, &used);

				if (used != amountText.size() ||
					!isfinite(amount) || amount < 0) {
					skipped++;
					continue;
				}
			}
			catch (const invalid_argument&) {
				skipped++;
				continue;
			}
			catch (const out_of_range&) {
				skipped++;
				continue;
			}

			if (spent.find(category) == spent.end()) {
				category = "misc";
			}

			spent[category] += amount;
			totalSpent += amount;
		}

		// Preserve cout's formatting for the rest of the program.
		auto oldFlags = cout.flags();
		auto oldPrecision = cout.precision();

		cout << "\nCATEGORY SPENDING SUMMARY\n";
		border();
		cout << '\n';

		cout << left << setw(22) << "Category"
			<< right << setw(14) << "Spent"
			<< setw(14) << "Percentage" << '\n';

		cout << fixed << setprecision(2);

		for (const auto& entry : spent) {
			double percentage = 0;

			if (totalSpent > 0) {
				percentage = (entry.second / totalSpent) * 100;
			}

			cout << left << setw(22) << entry.first
				<< right << setw(14) << entry.second
				<< setw(13) << percentage << "%\n";
		}

		border();
		cout << "\nTotal spent: " << totalSpent << '\n';

		if (skipped > 0) {
			cout << "Skipped invalid records: " << skipped << '\n';
		}

		cout.flags(oldFlags);
		cout.precision(oldPrecision);
	}
};