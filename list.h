#ifndef _LAB_10_PROJECT_LIST_
#define _LAB_10_PROJECT_LIST_

#include "employee.h"

struct Node {
	Node* next = nullptr;
	Node* prev = nullptr;

	Emp* emp;
};

void append_node(Node** head, Node** tail, Emp* emp);
int remove_node_by_id(Node** head, Node** tail, long id);
int remove_node_by_pesel(Node** head, Node** tail, long pesel);
int pop_node(Node** head, Node** tail, int pop_i);  // effectively remove by number in order
void delete_list(Node** head, Node** tail);  // delete and free memory of nodes themselvese as well as employee data
void delete_list_nodes(Node** head, Node** tail);  // delete and free memory only of nodes, employees and addresses unaffected
void show_list(Node* head);
void show_list_rm(Node* head);
void dbg_print_list(Node** head, Node** tail);

#endif