#include <iostream>
#include <stdio.h>

#include "conv.h"
#include "list.h"
#include "employee.h"

using namespace std;


void debug_prerun(Node** head, Node** tail);


void pause(void) {
	string dummy;

	cout << ". . .";
	getline(cin, dummy);
}


void clear(void) {
	system("cls");
}


long ask_int(string msg) {
	const int buf_size = 256;
	char buffer[buf_size];
	int conv_status = -1;
	int res;

	while (conv_status != 0) {
		cout << msg;
		cin.getline(buffer, buf_size);
		conv_status = to_int(&res, buffer, buf_size);

		if (conv_status != 0) {
			cout << "invalid input!\n";
		}
	}

	return res;
}


long ask_long(string msg) {
	const int buf_size = 256;
	char buffer[buf_size];
	int conv_status = -1;
	long res;

	while (conv_status != 0) {
		cout << msg;
		cin.getline(buffer, buf_size);
		conv_status = to_long(&res, buffer, buf_size);

		if (conv_status != 0) {
			cout << "invalid input!\n";
		}
	}

	return res;
}


void add_emp_dialog(Node** head, Node** tail) {
	const int buf_size = 256;
	char buffer[buf_size];
	int conv_status;

	// employee data & address data
	string name, surname, street, city;
	long pesel, phone_num;
	int house_num, post_code;

	cout << "Enter name: "; getline(cin, name);
	cout << "Enter surname: "; getline(cin, surname);
	pesel = ask_long("Enter pesel: ");
	phone_num = ask_long("Enter phone: ");

	cout << "Enter street: "; getline(cin, street);
	house_num = ask_int("Enter house num: ");
	cout << "Enter city: "; getline(cin, city);
	post_code = ask_int("Enter postal code: ");

	Address* new_adr = make_adr(street, house_num, city, post_code);
	Employee* new_emp = make_emp(name, surname, pesel, phone_num, new_adr);
	append_node(head, tail, new_emp);
}


void print_search_menu(void) {
	cout << "1 - search by name\n";
	cout << "2 - search by surname\n";
	cout << "3 - search by pesel\n";
	cout << "4 - search by job\n";
	cout << endl;
}


int search_by_dialog(int* search_opt) {
	const int buf_size = 256;
	char buffer[buf_size];
	int search_option;
	int status = 0, search_opt_status = 0;

	cout << "Search by: "; cin.getline(buffer, buf_size);
	search_opt_status = to_int(&search_option, buffer, buf_size);
	if (search_opt_status != 0) {
		// abort search
		status = 1;
	}

	*search_opt = search_option;
	return status;
}


void search_emp_dialog(Node** head, Node** tail) {
	/*
	search_by_opt == 1 -> search by name
	search_by_opt == 2 -> search by surname
	search_by_opt == 3 -> search by pesel
	search_by_opt == 4 -> search by job
	*/

	int search_opt, search_by_dialog_status, found_count = 0;
	string msg, job_str;
	string name, surname, job;
	long pesel;

	if (*head == nullptr) {
		cout << "No records";
		return;
	}

	print_search_menu();
	search_by_dialog_status = search_by_dialog(&search_opt);
	if (search_by_dialog_status != 0) {
		return;
	}

	switch (search_opt) {
	case 1: msg = "name"; break;
	case 2: msg = "surname"; break;
	case 3: msg = "pesel"; break;
	case 4: msg = "job"; break;
	default: return;  // unrecognized search option value
	}

	cout << "Enter " + msg + ": ";
	switch (search_opt) {  // uses intentional fallthroughs!
	case 1: getline(cin, name); break;
	case 2: getline(cin, surname); break;
	case 3: pesel = ask_long(""); break;
	case 4: getline(cin, job); break;
	default:;
	}

	// loop through employees and find ones with matching values
	Node* node_ptr = *head;
	while (node_ptr != nullptr) {
		if (   (search_opt == 1 && node_ptr->emp->name == name)
			|| (search_opt == 2 && node_ptr->emp->surname == surname)
			|| (search_opt == 3 && node_ptr->emp->pesel == pesel)
			|| (search_opt == 4 && node_ptr->emp->job == job) ) {

			found_count++;
			job_str = (node_ptr->emp->job.size() == 0) ? string("-") : node_ptr->emp->job;
			printf("#%d %d %s %s PESEL: %ld\n", found_count, node_ptr->emp->id, node_ptr->emp->name.c_str(), node_ptr->emp->surname.c_str(), node_ptr->emp->pesel);
			printf("ADDRESS: %s %d %d %s %ld\n", node_ptr->emp->address->street.c_str(), node_ptr->emp->address->house_num, node_ptr->emp->address->post_code, node_ptr->emp->address->city.c_str(), node_ptr->emp->phone_num);
			printf("%s $%d\n", job_str.c_str(), node_ptr->emp->salary);
			printf("- - - - - - - - - - - - - - - - - - - - -\n");
		}
		node_ptr = node_ptr->next;
	}

	if (found_count == 0) {
		cout << "No records found\n";
	}
}


void print_rm_menu(void) {
	cout << "1 - removy by pesel\n";
	cout << "2 - removy by ID\n";
	cout << "3 - removy by ordinal number\n";
	cout << endl;
}


int rm_by_dialog(int* rm_opt) {
	// allows user to define way of removing a record - by ID, ordinal number or pesel
	const int buf_size = 256;
	char buffer[buf_size];
	int rm_option;
	int status = 0, rm_opt_status = 0;
	
	cout << "Remove by: "; cin.getline(buffer, buf_size);
	rm_opt_status = to_int(&rm_option, buffer, buf_size);
	if (rm_opt_status != 0) {
		// invalid option - abort removal operation
		status = 1;
	}
	
	*rm_opt = rm_option;
	return status;
}


void rm_emp_dialog(Node** head, Node** tail) {
	/*
	rm_by_opt == 1 -> remove by pesel
	rm_by_opt == 2 -> remove by ID
	rm_by_opt == 3 -> remove by ordinal number
	*/

	int rm_by_opt, rm_by_dialog_status, rm_status;
	long rm_record_value;
	string msg;

	if (*head == nullptr) {
		cout << "No records to remove\n";
		return;
	}

	print_rm_menu();
	rm_by_dialog_status = rm_by_dialog(&rm_by_opt);
	if (rm_by_dialog_status) {
		return;
	}

	switch (rm_by_opt) {
	case 1: msg = "pesel"; break;
	case 2: msg = "ID"; break;
	case 3: msg = "ordinal number"; break;
	default: return;  // don't remove then
	}

	show_list_rm(*head);
	rm_record_value = ask_long("Enter employee " + msg + " to remove: ");
	if (rm_by_opt == 3) rm_record_value--;

	switch (rm_by_opt) {
	case 1: rm_status = remove_node_by_pesel(head, tail, rm_record_value); break;
	case 2: rm_status = remove_node_by_id(head, tail, rm_record_value); break;
	case 3: rm_status = pop_node(head, tail, static_cast<int>(rm_record_value)); break;
	default: return;
	}

	if (rm_status) {
		// unexisting value
		cout << "Can't find employee with such " + msg + " value!";
	}
}


void print_menu(void) {
	cout << "1 - add new employee\n";
	cout << "2 - search\n";  // TODO: task requires filtration
	cout << "3 - remove record\n";
	cout << "4 - show list of employees\n";
	//cout << "5 - export list\n";
	//cout << "6 - import list\n";
	cout << "9 - exit\n";
	cout << endl;
}


void run_menu(void) {
	Node* head = nullptr;
	Node* tail = nullptr;

	debug_prerun(&head, &tail);

	const int buf_size = 256;
	char buffer[buf_size];
	int menu_opt, conv_opt_status;
	

	bool running = true;
	while (running) {
		clear();
		print_menu(); cout << "Enter option: ";
		cin.getline(buffer, buf_size);
		conv_opt_status = to_int(&menu_opt, buffer, buf_size);
		if (conv_opt_status != 0) {
			cout << "Invalid option!\n";
			pause();
			continue;
		}

		switch (menu_opt) {
		case 1:
			add_emp_dialog(&head, &tail);
			break;
		case 2:
			search_emp_dialog(&head, &tail);
			break;
		case 3:
			rm_emp_dialog(&head, &tail);
			break;
		case 4:
			show_list(head);
			break;
		case 5:
			break;
		case 9:
			running = false;
			break;
		default:
			cout << "Invalid option!\n";
		}

		if (!running) {
			cout << "exiting...";
			break;
		}

		pause();
	}

	delete_list(&head, &tail);
}


void debug_prerun(Node** head, Node** tail) {
	Address* adr1 = make_adr("street1", 14, "Pozn", 42342);
	Employee* emp1 = make_emp("John", "Smith", 234234, 2804320, adr1);
	append_node(head, tail, emp1);

	Address* adr2 = make_adr("other street", 102, "Pozn", 59043);
	Employee* emp2 = make_emp("Jane", "Doe", 253442, 983492, adr2);
	append_node(head, tail, emp2);
}


void run_test(void) {
	Node* head = nullptr;
	Node* tail = nullptr;

	Address* adr1 = make_adr("st1", 1, "Pzn", 23424);
	Address* adr2 = make_adr("st2", 2, "Pzn", 73634);
	Address* adr3 = make_adr("st3", 3, "Pzn", 10293);

	Emp* emp1 = make_emp("John", "Smith", 12324, 23424, adr1);
	Emp* emp2 = make_emp("Jane", "Doe", 85673, 867686, adr2);
	Emp* emp3 = make_emp("Json", "Zbigniew", 24747, 35903, adr3);

	append_node(&head, &tail, emp1);
	append_node(&head, &tail, emp2);
	append_node(&head, &tail, emp3);
	remove_node_by_pesel(&head, &tail, emp3->pesel);
	
	dbg_print_list(&head, &tail);

	delete_list(&head, &tail);
}


int main(void) {
	//run_test();
	run_menu();
	return 0;
}
