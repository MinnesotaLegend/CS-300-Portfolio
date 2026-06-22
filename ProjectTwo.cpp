/*
* Project Two
* CS 300 Analysis and Design
* Brady Peternell
* 
* Advising Assistance Program
* 
* Loads course data into a Binary Search Tree and allows advisors to view a sorted course
* list or search for individual course information and prerequisites.
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

// Course structure used to store course information
struct Course {
	string courseNumber;
	string courseTitle;
	vector<string> prerequisites;
};

// Binary Search Tree node
struct Node {
	Course course;
	Node* left;
	Node* right;

	Node(Course aCourse) {
		course = aCourse;
		left = nullptr;
		right = nullptr;
	}
};

// Binary Search Tree class
class BinarySearchTree {
private:
	Node* root;

public:
	BinarySearchTree() {
		root = nullptr;
	}

	void Insert(Course course);
	void PrintCourseList();
	Course Search(string courseNumber);
};

// Insert a course into the Binary Search Tree 
void BinarySearchTree::Insert(Course course) {

	// Create root node if tree is empty
	if (root == nullptr) {
		root = new Node(course);
		return;
	}

	Node* current = root;

	while (true) {

		if (course.courseNumber < current->course.courseNumber) {

			if (current->left == nullptr) {
				current->left = new Node(course);
				return;
			}

			current = current->left;
		}
		else {

			if (current->right == nullptr) {
				current->right = new Node(course);
				return;
			}

			current = current->right;
		}
	}
}

// Helper function for in-order traversal
void InOrder(Node* node) {
	if (node == nullptr) {
		return;
	}

	InOrder(node->left);

	cout << node->course.courseNumber
		<< ", "
		<< node->course.courseTitle
		<< endl;

	InOrder(node->right);
}

// Display all courses in alphanumeric order
void BinarySearchTree::PrintCourseList() {
	InOrder(root);
}

// Search the Binary Search Tree for a specific course number
Course BinarySearchTree::Search(string courseNumber) {
	Node* current = root;

	while (current != nullptr) {
		if (current->course.courseNumber == courseNumber) {
			return current->course;
		}
		else if (courseNumber < current->course.courseNumber) {
			current = current->left;
		}
		else {
			current = current->right;
		}
	}

	Course course;
	course.courseNumber = "";
	return course;
}

// Remove extra spaces from the beginning and end of a string
string trim(string text) {
	text.erase(0, text.find_first_not_of(" \t\r\n"));
	text.erase(text.find_last_not_of(" \t\r\n") + 1);
	return text;
}

// Load course data from the CSV file into the Binary Search Tree
void loadCourses(string fileName, BinarySearchTree& bst) {
	ifstream file(fileName);

	if (!file.is_open()) {
		cout << "Error: could not open file." << endl;
		return;
	}

	string line;

	while (getline(file, line)) {
		stringstream ss(line);
		string item;
		vector<string> tokens;

		while (getline(ss, item, ',')) {
			tokens.push_back(trim(item));
		}

		if (tokens.size() < 2) {
			cout << "Error: Invalid course data format." << endl;
			continue;
		}

		Course course;
		course.courseNumber = tokens[0];
		course.courseTitle = tokens[1];

		for (size_t i = 2; i < tokens.size(); ++i) {
			if (tokens[i] != "") {
				course.prerequisites.push_back(tokens[i]);
			}
			
		}

		bst.Insert(course);
	}
	
	file.close();

	cout << "Course data loaded successfully." << endl;
}

// Main program function
int main() {

	// Create the Binary Search Tree used to store course data
	BinarySearchTree bst;

	string fileName;
	int choice = 0;
	bool dataLoaded = false;

	cout << "Welcome to the course planner." << endl;

	// Continue displaying the menu until the user chooses to exit
	while (choice != 9) {

		cout << endl;
		cout << "1. Load Data Structure." << endl;
		cout << "2. Print Course List." << endl;
		cout << "3. Print Course." << endl;
		cout << "9. Exit" << endl;
		cout << endl;
		cout << "What would you like to do? ";

		if (!(cin >> choice)) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid input. Please enter a number." << endl;
			continue;
		}

		// Load course data from file into the BST
		if (choice == 1) {

			cout << "Enter the file name: ";
			
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			getline(cin, fileName);

			// Verify the file exists before attempting to load data
			ifstream testFile(fileName);

			if (testFile.is_open()) {
				testFile.close();

				loadCourses(fileName, bst);
				dataLoaded = true;
			}
			else {
				cout << "Error: could not open file." << endl;
			}
		}

		// Display all courses in alphanumeric order
		else if (choice == 2) {
			if (!dataLoaded) {
				cout << "Please load the course data first." << endl;
			}
			else {
				cout << "Here is a sample schedule:" << endl;
				bst.PrintCourseList();
			}
		}

		// Search for and display a specific course
		else if (choice == 3) {
			if (!dataLoaded) {
				cout << "Please load the course data first." << endl;
			}
			else {
				string courseNumber;

				cout << "What course do you want to know about? ";
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				getline(cin, courseNumber);

				// Convert input to uppercase for consistent searching
				transform(courseNumber.begin(),
					courseNumber.end(),
					courseNumber.begin(),
					::toupper);

				Course course = bst.Search(courseNumber);

				if (course.courseNumber == "") {
					cout << "Course not found." << endl;
				}
				else {

					cout << course.courseNumber
						<< ", "
						<< course.courseTitle
						<< endl;

					// Display prerequisite information
					if (course.prerequisites.empty()) {
						cout << "Prerequisites: None" << endl;
					}
					else {
						cout << "Prerequisites: ";

						for (size_t i = 0; i < course.prerequisites.size(); ++i) {

							// Search each prerequisite so both course number and title can be displayed
							Course prereq = bst.Search(course.prerequisites[i]);

							if (prereq.courseNumber != "") {
								cout << prereq.courseNumber << ", " << prereq.courseTitle;
							}
							else {
								cout << course.prerequisites[i];
							}

							if (i < course.prerequisites.size() - 1) {
								cout << ", ";
							}
						}

						cout << endl;
					}
				}
			}
		}

		// Exit the application
		else if (choice == 9) {

			cout << "Thank you for using the course planner!" << endl;
		}

		// Handle invalid menu selections
		else {

			cout << choice << " is not a valid option." << endl;
		}
	}

	return 0;
}
