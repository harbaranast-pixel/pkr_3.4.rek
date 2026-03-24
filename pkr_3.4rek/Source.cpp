#include <iostream>
using namespace std;

typedef int Info;
struct Elem
{
	Elem* link;
	Info info;
};

void append(Elem*& head, int value, Elem* current = nullptr);
bool SameElem(Elem* head, Elem* current = nullptr, Elem* checker = nullptr);
void printListCircular(Elem* head, Elem* current = nullptr);
void clearListCircular(Elem*& head, Elem* current = nullptr);

void append(Elem*& head, int value, Elem* current)
{
	if (head == nullptr)
	{
		head = new Elem;
		head->info = value;
		head->link = head; 
		return;
	}

	if (current == nullptr) current = head; 

	if (current->link == head) 
	{
		Elem* tmp = new Elem;
		tmp->info = value;
		tmp->link = head;
		current->link = tmp;
		return;
	}
	append(head, value, current->link);
}

bool SameElem(Elem* head, Elem* current, Elem* checker)
{
	if (head == nullptr || head->link == head) return false;

	if (current == nullptr) {
		current = head;
		checker = current->link;
	}

	if (checker == head) {
		if (current->link == head) return false;

		return SameElem(head, current->link, current->link->link);
	}

	if (current->info == checker->info) return true;

	return SameElem(head, current, checker->link);
}

void printListCircular(Elem* head, Elem* current)
{
	if (head == nullptr) return;
	if (current == nullptr) current = head; 

	cout << current->info << " -> ";

	if (current->link == head) {
		cout << "(returning to the beginning)" << endl;
		return;
	}

	printListCircular(head, current->link);
}

void clearListCircular(Elem*& head, Elem* current)
{
	if (head == nullptr) return;
	if (current == nullptr) current = head->link; 

	if (current == head) {
		delete head;
		head = nullptr;
		return;
	}

	Elem* nextElem = current->link;
	delete current;

	clearListCircular(head, nextElem);
}

int main()
{
	Elem* head = nullptr;

	append(head, 1);
	append(head, 2);
	append(head, 3);
	append(head, 4);
	append(head, 2);

	cout << "List: ";
	printListCircular(head);

	if (SameElem(head)) {
		cout << "If there are the same elements: Yes (1)" << endl;
	}
	else {
		cout << "If there are the same elements: No (0)" << endl;
	}

	clearListCircular(head);

	return 0;
}