#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;
class GroceryTracker {
private: 
	map<string, int> itemFrequency;

public:
	void LoadData();
	int GetItemFrequency(string item);
	void PrintAllFrequencies();
	void PrintHistogram();
	void CreateBackupFile();
};

void GroceryTracker::LoadData() {
	ifstream inputFile("CS210_Project_Three_Input_File.txt");
	string item;

	while (inputFile >> item) {
		itemFrequency[item]++;
	}

	inputFile.close();
}

int GroceryTracker::GetItemFrequency(string item) {
	if (itemFrequency.find(item) != itemFrequency.end()) {
		return itemFrequency[item];
	}

	return 0;
}

void GroceryTracker::PrintAllFrequencies() {
	for (const auto& item : itemFrequency) {
		cout << item.first << " " << item.second << endl;
	}
}

void GroceryTracker::PrintHistogram() {
	for (const auto& item : itemFrequency) {
		cout << item.first << " ";

		for (int i = 0; i < item.second; i++) {
			cout << "*";
		}

		cout << endl;
	}
}

void GroceryTracker::CreateBackupFile() {
	ofstream outputFile("frequency.dat");

	for (const auto& item : itemFrequency) {
		outputFile << item.first << " " << item.second << endl;
	}

	outputFile.close();
}

int main() {
	GroceryTracker tracker;
	int choice = 0;
	string searchItem;

	tracker.LoadData();
	tracker.CreateBackupFile();

	while (choice != 4) {
		cout << endl;
		cout << "Corner Grocer Menu" << endl;
		cout << "1. Search for an item" << endl;
		cout << "2. Display all item frequencies" << endl;
		cout << "3. Display histogram" << endl;
		cout << "4. Exit" << endl;
		cout << "Enter your choice: ";

		cin >> choice;

		if (choice == 1) {
			cout << "Enter the item name: ";
			cin >> searchItem;

			cout << searchItem << " "
				<< tracker.GetItemFrequency(searchItem) << endl;
		}
		else if (choice == 2) {
			tracker.PrintAllFrequencies();
		}
		else if (choice == 3) {
			tracker.PrintHistogram();
		}
		else if (choice == 4) {
			cout << "Exiting program." << endl;
		}
		else {
			cout << "Invalid choice. Please enter 1 through 4." << endl;
		}
	}

	return 0;
}