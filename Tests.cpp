#include<iostream>
#include<vector>
#include<string>
using namespace std;

struct Question {
	string text;
	string answers[4];
	char correct;
};

struct Test {
	string name;
	vector<Question> questions;
};

vector<Test> tests;

void adminMenu();
void guestMenu();

void createTest() {
	Test t;
	cout << "Enter name of the test: ";
	cin.ignore();
	getline(cin, t.name);

	int n;
	cout << "Enter amount of answers: ";
	cin >> n;

	for (int i = 0; i < n; i++) {
		Question q;
		cout << "\nQuestion " << i + 1 << ": ";
		cin.ignore();
		getline(cin, q.text);

		cout << "Enter 4 variants of answers:" << endl;
		for (int j = 0; j < 4; j++) {
			cout << char('a' + j) << ") ";
			getline(cin, q.answers[j]);
		}

		cout << "Correct answer: ";
		cin >> q.correct;
		q.correct = tolower(q.correct);

		t.questions.push_back(q);
	}
	tests.push_back(t);
	cout << "\nTest \"" << t.name << "\" created successfully" << endl;
}

void showTests() {
	if (tests.empty()) {
		cout << "There are 0 testes created rn" << endl;
		return;
	}
	cout << "||| TESTES ||| " << endl;
	for (size_t i = 0; i < tests.size(); i++) {
		cout << i + 1 << '. ' << tests[i].name << endl;
	}
}

void delTest() {
	showTests();
	if (tests.empty()) return;

	int num;
	cout << "Enter the num of test to del: ";
	cin >> num;

	if (num < 1 || num >(int)tests.size()) {
		cout << "Incorrect num" << endl;
		return;
	}

	cout << "Test \"" << tests[num - 1].name << "\" was deleted successfully" << endl;
	tests.erase(tests.begin() + num - 1);
}

void passTest() {
	showTests();
	if (tests.empty()) return;

	int num;
	cout << "Choose the test`s num: ";
	cin >> num;

	if (num < 1 || num >(int)tests.size()) {
		cout << "Incorrect num" << endl;
		return;
	}

	Test& t = tests[num - 1];
	int correct = 0;

	cout << "\n ||| The Test`s Start ||| \"" << t.name << "\"" << endl;

	for (size_t i = 0; i < t.questions.size(); i++) {
		cout << "\n" << i + 1 << ". " << t.questions[i].text << endl;
		for (int j = 0; j < 4; j++) {
			cout << char('a' + j) << ") " << t.questions[i].answers[j] << endl;
		}
		char answer;
		cout << "Enter ur answer: ";
		cin >> answer;
		answer = tolower(answer);

		if (answer == t.questions[i].correct)
			correct++;
	}
	cout << "U have " << correct << " correct answers out of " << t.questions.size();
}

void adminMenu() {
	int choice;
	do {
		cout << "\n||| Admin Menu |||" << endl;
		cout << "1. Create test" << endl;
		cout << "2. Show tests" << endl;
		cout << "3. Del tests" << endl;
		cout << "4. Exit" << endl;
		cout << "Ur choice: ";

		cin >> choice;

		switch (choice)
		{
		case 1:
			createTest(); break;
		case 2:
			showTests(); break;
		case 3:
			delTest(); break;
		case4: cout << "Getting back to the hub..." << endl; break;
		default:
			cout << "Incorrect choice" << endl;
		}
	} while (choice != 4);
}

void guestMenu() {
	int choice;
	do {
		cout << "\n||| Guest Menu |||" << endl;
		cout << "1. Pass test" << endl;
		cout << "2. Show tests" << endl;
		cout << "3. Exit" << endl;
		cout << "Ur choice: ";

		cin >> choice;

		switch (choice)
		{
		case 1: 
			passTest(); break;
		case 2:
			showTests(); break;
		case 3:
			cout << "Getting back to the hub..." << endl; break;
		default:
			cout << "Incorrect choice" << endl;
		}
	} while (choice != 3);
}

int main() {
	string adminPassword = "P48";
	int choice;

	do {
		cout << "\n||| Choosing user |||" << endl;
		cout << "1. Admin" << endl;
		cout << "2. Guest" << endl;
		cout << "3. Exit" << endl;
		cout << "Ur choice: ";
		cin >> choice;

		if (choice == 1) {
			string pass;
			cout << "Enter password: ";
			cin >> pass;
			if (pass == adminPassword) adminMenu();
			else cout << "Incorrect pass" << endl;
		}
		else if (choice == 2) guestMenu();
		else if (choice == 3) cout << "Ty for using!";
		else cout << "Incorrect choice" << endl;
	} while (choice != 3);
};
