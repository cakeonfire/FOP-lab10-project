#include <iostream>
#include <stdio.h>

#include "list.h"

using namespace std;


void append_node(Node** head, Node** tail, Emp* emp) {
	Node* new_node = new Node;
	new_node->emp = emp;
	new_node->prev = *tail;

	if (*head == nullptr) {  // no elements yet
		*head = new_node;
		*tail = new_node;
		return;
	}
	
	(*tail)->next = new_node;
	*tail = new_node;
}


void _remove_node(Node** head, Node** tail, Node* node) {
	// internal node remove function used by pop and possibly other remove wrappers
	if (node == nullptr) return;

	if (node->prev == nullptr) {
		*head = node->next;
	}
	else {
		node->prev->next = node->next;
	}

	if (node->next == nullptr) {
		*tail = node->prev;
	}
	else {
		node->next->prev = node->prev;
	}
	delete node;
}



int remove_node_by_id(Node** head, Node** tail, long id) {  // remove by id or pesel
	int status = 0;
	Node* node_ptr = *head;
	Node* del_node;

	if (*head == nullptr) {  // empty list
		status = 1;
		return status;
	}

	if (node_ptr->emp->id == id) {  // remove first
		if (node_ptr->next == nullptr) {  // 1-element long
			*head = nullptr;
			*tail = nullptr;
		}
		else {
			*head = node_ptr->next;
			(*head)->prev = nullptr;
		}
		delete node_ptr;
		return status;
	}

	bool node_found = false;
	while (node_ptr->next != nullptr) {  // locates node previous to the one being deleted, unless reached the end with no find
		if (node_ptr->next->emp->id == id) {
			node_found = true;
			break;
		}
		node_ptr = node_ptr->next;
	}

	// if node just not found
	if (!node_found) {
		status = 1;
		return status;
	}

	del_node = node_ptr->next;
	// delete last node
	if (node_ptr->next->next == nullptr) {
		*tail = node_ptr;
		node_ptr->next = nullptr;
	}
	else {
		del_node->prev->next = del_node->next;
		del_node->next->prev = del_node->prev;
	}

	delete del_node;
	return status;
}


int remove_node_by_pesel(Node** head, Node** tail, long pesel) {
	int status = 0;

	if (*head == nullptr) {
		status = 1;
		return status;
	}

	bool node_found = false;
	Node* node_ptr = *head;
	while (node_ptr != nullptr) {
		if (node_ptr->emp->pesel == pesel) {
			node_found = true;
			break;
		}
		node_ptr = node_ptr->next;
	}

	if (node_found) {
		_remove_node(head, tail, node_ptr);
	}
	else {
		status = 1;
	}
	return status;
}


int pop_node(Node** head, Node** tail, int pop_i) {
	int status = 0;

	if (*head == nullptr) {
		status = 1;
		return status;
	}

	int i = 0;
	bool node_found = false;
	Node* node_ptr = *head;
	while (node_ptr != nullptr) {
		if (i == pop_i) {
			node_found = true;
			break;
		}
		node_ptr = node_ptr->next;
		i++;
	}
	if (node_found) {
		_remove_node(head, tail, node_ptr);
	}
	else {
		status = 1;
	}

	return status;
}


void delete_list(Node** head, Node** tail) {
	Node* node_ptr = *head;
	Node* del_node;
	while (node_ptr != nullptr) {
		del_node = node_ptr;
		node_ptr = node_ptr->next;
		delete del_node->emp->address;
		delete del_node->emp;
		delete del_node;
	}
}


void delete_list_nodes(Node** head, Node** tail) {
	Node* node_ptr = *head;
	Node* del_node;
	while (node_ptr != nullptr) {
		del_node = node_ptr;
		node_ptr = node_ptr->next;
		delete del_node;
	}
}


void show_list(Node* head) {
	Node* node_ptr = head;
	int i = 0;

	string street, city;
	int house_num, post_code;
	long phone_num;

	string job;
	int salary;

	while (node_ptr != nullptr) {
		printf("#%d ID:%ld %s %s PESEL: %ld\n", i+1, node_ptr->emp->id, node_ptr->emp->name.c_str(), node_ptr->emp->surname.c_str(), node_ptr->emp->pesel);
		//printf("ADRES: %s %d %d %s %ld\n", node_ptr->emp->address->street.c_str(), node_ptr->emp->address->house_num, node_ptr->emp->address->post_code, node_ptr->emp->address->city.c_str(), node_ptr->emp->phone_num);
		street = node_ptr->emp->address->street;
		city = node_ptr->emp->address->city;
		house_num = node_ptr->emp->address->house_num;
		post_code = node_ptr->emp->address->post_code;
		phone_num = node_ptr->emp->phone_num;

		job = (node_ptr->emp->job.size() == 0) ? string("-") : node_ptr->emp->job;
		salary = node_ptr->emp->salary;
		printf("ADDRESS: %s %d %d %s %ld\n", street.c_str(), house_num, post_code, city.c_str(), phone_num);
		//printf("%s $%d\n", node_ptr->emp->job.c_str(), node_ptr->emp->salary);
		printf("%s $%d\n", job.c_str(), salary);
		printf("- - - - - - - - - - - - - - - - - - - - -\n");
		node_ptr = node_ptr->next;
		i++;
	}
	cout << endl;
}


void show_list_rm(Node* head) {
	// print minimal list of entries for removal
	Node* node_ptr = head;
	int i = 0;
	while (node_ptr != nullptr) {
		printf("#%d ID:%ld %s %s PESEL: %ld (%s)\n", i+1, node_ptr->emp->id, node_ptr->emp->name.c_str(), node_ptr->emp->surname.c_str(), node_ptr->emp->pesel, node_ptr->emp->job.c_str());
		node_ptr = node_ptr->next;
		i++;
	}
}


void dbg_print_list(Node** head, Node** tail) {
	Node* node_ptr = *head;
	int i = 0;
	while (node_ptr != nullptr) {
		cout << "(" << i << " " << node_ptr->emp->name << " " << node_ptr->emp->surname << " id:" << node_ptr->emp->id << ") <-> ";
		node_ptr = node_ptr->next;
		i++;
	}
}
