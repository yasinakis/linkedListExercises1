

#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;
// This is our node class
class dayNode {
public:

	
	int day;
	string title;
	string content;
	string priority;
	dayNode* next;
	dayNode* prev;
};

// This is our add event function.
int addEvent(dayNode* head) {
	int chosedDay;
	cout << "Enter the day (1-30) to add an event: ";
	cin >> chosedDay;
	cin.ignore();
	// Validate input
	if (chosedDay < 1 || chosedDay > 30) {
		cout << "Invalid day. Please try again." << endl;
		return addEvent(head);
	}
	
	dayNode* temp = head;
	for (int i = 1; i < chosedDay; i++) {
		temp = temp->next;
	}
	if (temp->title != "Empty") {
		cout << "An event already exists on this day. Please choose another day." << endl;
		return addEvent(head);
	}
	// Get event details from user
	cout << "Enter event title: ";
	getline(cin, temp->title);
	cout << "Enter event content: ";
	getline(cin, temp->content);
	cout << "Enter event priority (High/Medium/Low): ";
	getline(cin, temp->priority);
	cout << "Event added successfully!" << endl;
	return true;
	
}
// This is our edit event function.
int editEvent(dayNode* head) {
	cout << "Enter the day number which you want to edit: ";
	int chosedDay;
	cin >> chosedDay;
	cin.ignore();
	if (chosedDay < 1 || chosedDay > 30) {
		cout << "Invalid day. Please try again." << endl;
		return editEvent(head);
	}
	dayNode* temp = head;
	for (int i = 1; i < chosedDay; i++) {
		temp = temp->next;
	}
	
	cout << "Your event is: " << endl;
	cout <<"Title is : " << temp->title << endl;
	cout << "Content is : " << temp->content << endl;
	cout << "Priority is : " <<temp->priority << endl;
	cout << "Enter new event title: " << endl;
	getline(cin, temp->title);
	cout << "Enter new event content: " << endl;
	getline(cin, temp->content);
	cout << "Enter new event priority (High/Medium/Low): " << endl;
	getline(cin, temp->priority);
	cout << "Event edited successfully!" << endl;
	return true;

}
// This is our show event function.
int showEvent(dayNode* head) {
	cout << "Enter the day number which you want to show: ";
	int chosedDay;
	cin >> chosedDay;
	cin.ignore();
	if (chosedDay < 1 || chosedDay > 30) {
		cout << "Invalid day. Please try again." << endl;
		return showEvent(head);
	}
	dayNode* temp = head;
	for (int i = 1; i < chosedDay; i++) {
		temp = temp->next;
	}
	cout << "Your event is: " << endl;
	cout << "Title is : " << temp->title << endl;
	cout << "Content is : " << temp->content << endl;
	cout << "Priority is : " << temp->priority << endl;
	cout << "MENU" << endl;
	cout << "Previous day events (press p)" << endl;
	cout << "Next day events (press n)" << endl;
	cout << "Exit to main menu (press q)" << endl;
	char choice;
	cin >> choice;
	switch (choice) {
	case 'p':
		if (temp->prev != NULL) {
			temp = temp->prev;
			cout << "Your event is: " << endl;
			cout << "Title is : " << temp->title << endl;
			cout << "Content is : " << temp->content << endl;
			cout << "Priority is : " << temp->priority << endl;
		}

		return showEvent(head);
	case 'n':
		if (temp->next != NULL) {
			temp = temp->next;
			cout << "Your event is: " << endl;
			cout << "Title is : " << temp->title << endl;
			cout << "Content is : " << temp->content << endl;
			cout << "Priority is : " << temp->priority << endl;
		}
		return showEvent(head);
	case 'q':
		return true;
	default:
		cout << "Invalid choice. Please try again." << endl;
		return showEvent(head);
	}
}
// This is our delete event function.
int deleteEvent(dayNode* head) {
	int choice;
	cout << "Enter the day number which you want to delete" << endl;
	cin >> choice;
	// Validate input
	if (choice < 1 || choice > 30) {
		cout << "Invalid number . Please enter a number between 1 and 30" << endl;
		return deleteEvent(head);
	}
	dayNode* temp = head;
	for (int i = 1; i < choice; i++) {
		temp = temp->next;
	}
	// Check if event not exists
	if (temp->title == "Empty" || temp->content == "Empty" || temp->priority == "Empty") {
		cout << "No event exists on this day." << endl;
		
	}
	// Delete event by setting its fields to "Empty"
	temp->title = "Empty";
	temp->content = "Empty";
	temp->priority = "Empty";
	cout << "Event deleted successfully!" << endl;
	return true;
	
}

// This is our main function. Firstly we create our circular doubly linked list with 30 nodes. 
// Then in the while loop we show our menu and call the functions according to user's choice.
// All functions which defined above are returning true because of this if you not choose exit option you can keep using the program.
int main()
{
	dayNode* head = NULL;
	dayNode* tail = NULL;

	// Here we create our linked list with 30 nodes
	for (int i = 0; i < 30; i++) {
		dayNode* newdayNode = new dayNode;
		newdayNode->day = i + 1;
		newdayNode->title = "Empty";
		newdayNode->content = "Empty";
		newdayNode->priority = "Empty";
		if (head == NULL) {
			head = newdayNode;
			tail = newdayNode;
			newdayNode->next = NULL;
			newdayNode->prev = NULL;
		}
		else {
			tail->next = newdayNode;
			newdayNode->prev = tail;
			newdayNode->next = NULL;
			tail = newdayNode;
		}
		
	}
	// In there we make the linked list circular
	head->prev = tail;
	tail->next = head;
	// This is our menu loop
	while (true) {
		int choice;
		cout << "Menu Options:" << endl;
		cout << "1. Add event" << endl;
		cout << "2. Edit event" << endl;
		cout << "3. Show event" << endl;
		cout << "4. Delete event" << endl;
		cout << "5. Exit" << endl;
		cin >> choice;
		switch (choice) {
		case 1:
			addEvent(head);
			break;
		case 2:
			editEvent(head);
			break;
		case 3:
			showEvent(head);
			break;
		case 4:
			deleteEvent(head);
			break;
		case 5:
			return 0;
		default:
			cout << "Invalid choice. Please try again." << endl;
			
		}
	}
	
}

