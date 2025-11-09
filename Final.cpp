#include<iostream>
#include<vector>
#include<string>
using namespace std;

class Question {
	string text;
	string answers[4];
	char correct;
public:
	void create() {
		cout << "Enter question: " << endl;
		cin.ignore();
		getline(cin, text);

		cout << "Enter 4 variants of answers:" << endl;
		for (int i = 0; i < 4; i++) {
			cout << char('a' + i) << ") ";
			getline(cin, answers[i]);
		}

		cout << "Correct answer: ";
		cin >> correct;
		correct = tolower(correct);
	}

	bool answerCheck(char answer) const {
		return tolower(answer) == correct;
	}

	void show(int index) const {
		cout << "\n" << index + 1 << ". " << text << endl;
		for (int i = 0; i < 4; i++) {
			cout << char('a' + i) << ") " << answers[i] << endl;
		}
	}
};

class Test {
	string name;
	vector<Question> questions;
public:
	void create() {
		cout << "Enter name of the test: ";
		cin.ignore();
		getline(cin, name);

		int n;
		cout << "Enter amount of answers: ";
		cin >> n;

		for (int i = 0; i < n; i++) {
			Question q;
			cout << "\nQuestion " << i + 1 << ": ";
			q.create();
			questions.push_back(q);
		}
		cout << "\nTest \"" << name << "\" created successfully" << endl;
	}
	
	void printName(int index) const {
		cout << index + 1 << ". " << name << endl;
	}

	string getName() const {
		return name;
	}

	void pass() const {
		if (questions.empty()) {
			cout << "An error occurred, this test has 0 questions!" << endl;
			return;
		}

		int correct = 0;

		cout << "\n ||| The Test`s Start ||| \"" << name << "\"" << endl;
		for (size_t i = 0; i < questions.size(); i++) {
			questions[i].show(i);
			char answer;
			cout << "Enter ur answer: ";
			cin >> answer;
			if (questions[i].answerCheck(answer)) correct++;
			cout << "U have " << correct << " correct answers out of " << questions.size();
		}
	}
};

class Programme {
private:
	vector<Test> tests;
	string adminPassword = "P48";
public:
	void execute() {
		int choice;

		do {
			cout << "\n||| Choosing user |||" << endl;
			cout << "1. Admin" << endl;
			cout << "2. Guest" << endl;
			cout << "3. Exit" << endl;
			cout << "Ur choice: ";
			cin >> choice;
			
			switch (choice) {
			case 1:
				logAdm(); break;
			case 2: 
				guestMenu(); break;
			case 3: 
				cout << "\nTy for using!\n"; break;
			default:
				cout << "Incorrect choice" << endl;
			} 
		} while (choice != 3);
	}
private:
	void logAdm() {
		string pass;
			cout << "Enter password: ";
			cin >> pass;
			if (pass == adminPassword) adminMenu();
			else cout << "Incorrect pass" << endl;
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

	void createTest() {
		Test t;
		t.create();
		tests.push_back(t);
	}

	void showTests() {
		if (tests.empty()) {
			cout << "There are 0 testes created rn" << endl;
			return;
		}
		cout << "||| TESTS ||| " << endl;
		for (size_t i = 0; i < tests.size(); i++) {
			tests[i].printName(i);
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

		cout << "Test \"" << tests[num - 1].getName() << "\" was deleted successfully" << endl;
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

		tests[num - 1].pass();
	}
};

int main() {
	Programme p;
	p.execute();
};
