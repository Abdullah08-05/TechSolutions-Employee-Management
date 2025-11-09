#include <iostream>
#include <string>
using namespace std;
//making employee class
class employee {
	//private 
private:
	//details
	string name;
	int id;
	float salary;

	//pointer for deep vs shallow copy
	char* performance;

	//static mem
	static int employeecount;

	//static const mem
	static const string CompanyName;

	//public
public:
	//constructor initializer list
	employee(string n, int i, float s, const char* perfo) :name(n), id(i), salary(s) {

		//deep copy
		performance = new char[strlen(perfo) + 1];
		strcpy_s(performance, strlen(perfo) + 1, perfo);
		employeecount++;

	}


	//now copyconstructor
	employee(const employee& e) {
		name = e.name;
		id = e.id;
		salary = e.salary;

		//deep copy
		performance = new char[strlen(e.performance) + 1];
		strcpy_s(performance, strlen(e.performance) + 1, e.performance);

		employeecount++;
	}

	//destructor

	~employee() {

		//delte dynamic data

		delete[]performance;
	}

	//functions

	//const function to display data

	void display()const {
		cout << "Company:" << CompanyName << endl;
		cout << "Employee Name is: " << name << endl;
		cout << "Employee ID is: " << id << endl;
		cout << "Employee salary is: " << salary << " R.s" << endl;
		cout << "Performance of employee is: " << performance << endl;
		cout << "--------------------------------------" << endl;
	}

	//modify of salary this pointer
	void setsalary(float salary) {

		//this pinter
		this->salary = salary;
	}

	//function to modify performance with deep copy
	void setperformance(const char* perfo) {
		delete[]performance;
		performance = new char[strlen(perfo) + 1];
		strcpy_s(performance, strlen(perfo) + 1, perfo);

	}

	//static function to show employee count

	static void showcount() {
		cout << "Total Employees: " << employeecount << endl;
	}

	//returning an objet using function

	employee duplicateRecord() {
		return *this;
	}


	//function obj as argue

	static void comparesalary(const employee& e1, const employee& e2) {
		cout << "Comparing salary of employess: " << endl;
		if (e1.salary > e2.salary)
			cout << e1.name << " have high salary" << endl;
		else if (e2.salary > e1.salary)
			cout << e2.name << " have high salary" << endl;
		else
			cout << "Both " << e1.name << " and " << e2.name << " have same salary" << endl;

	}
};

//static member intial with ::
int employee::employeecount = 0;
const string employee::CompanyName = "Tech Solutions";
int main() {

	cout << "--------------Employee Information--------------" << endl;

	//dynamic obj
	employee* e1 = new employee("Abdullah", 63, 88000, "Excellent");
	e1->display();

	//return obj from function
	cout << "This is duplicate record" << endl;
	employee e2 = e1->duplicateRecord();

	//now deep copy shown

	e1->display();
	cout << "This is deep copy" << endl;
	cout << "Before modifying" << endl;
	e2.display();

	//now modify
	e1->setsalary(80000);
	e1->setperformance("Average");

	cout << "After modify original object: " << endl;
	e1->display();
	e2.display();

	//pass obj as argue

	employee::comparesalary(*e1, e2);

	//static function to show employee count

	employee::showcount();


	//free memory
	delete e1;


	return 0;
}
